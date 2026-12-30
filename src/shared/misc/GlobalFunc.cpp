// Functions of shared/misc/GlobalFunc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <stddef.h>
#include <stdlib.h>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/VtableObject.h"
#include "shared/FixedString.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/NiTNewInterface.h"
#include "shared/RefCounted.h"
#include "fields/BSEffectShaderData.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "types/NiCollisionObject.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCamera.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/NiTextKeyExtraData.h"
#include "types/NiFrustumPlanes.h"
#include "enums/BSVisit.h"

// @f4 0x1401ce9f0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* GlobalFunc_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1401cea10  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool GlobalFunc_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::GlobalFunc_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1401cea50  shared/misc/GlobalFunc.cpp:97
extern "C" __declspec(dllimport) int GetUserNameA(char* name, unsigned long* length);
extern "C" __declspec(dllimport) int sprintf(char* buffer, const char* format, ...);

extern char userNameG[512];

struct UserIdentityCache
{
    void FillUserNameGlobal();
};

void UserIdentityCache::FillUserNameGlobal()
{
    unsigned long nameCapacity = sizeof(userNameG);
    if (GetUserNameA(userNameG, &nameCapacity))
    {
        char diagnostic[272];
        sprintf(diagnostic, "User Name: %s", userNameG);
    }
}

// @f4 0x1401ceaa0  shared/misc/GlobalFunc.cpp:123
namespace ns_GetHighestPriority {
extern uint16_t NiInterpController_INVALID_INDEX;
extern uint8_t NiMultiTargetTransformController_ms_RTTI;

struct NiTimeController;

extern "C" NiTimeController* NiObjectNET_GetController(void* obj, const void* type);


struct PriorityEntry
{
	uint8_t pad00[0x1C];
	int8_t priority;
	uint8_t pad1D[0x2B];
};

struct PriorityController
{
	uint8_t pad00[0x48];
	PriorityEntry* entries;
	void** items;
	uint16_t count;
};

// src: PC_PDB_2019 0x1401ceaa0
int GetHighestPriority(NiAVObject* apRoot, NiAVObject* apObj)
{
	if (!apRoot || !apObj)
		return 0;

	PriorityController* controller = (PriorityController*)NiObjectNET_GetController(apRoot, &NiMultiTargetTransformController_ms_RTTI);
	if (!controller)
		return 0;

	int count = (uint16_t)controller->count;
	uint16_t index = 0;
	if (count <= 0)
		return 0;

	void** items = controller->items;
	do
	{
		if (items[index] == apObj)
		{
			if (index == NiInterpController_INVALID_INDEX)
				return 0;
			return controller->entries[index].priority;
		}
		++index;
	} while ((uint16_t)index < count);

	return 0;
}
}   // namespace ns_GetHighestPriority

// @f4 0x1401ceb20  shared/misc/GlobalFunc.cpp:146
namespace ns_RemoveScabbard {
// RemoveScabbard  // src: PDB 1.10.155

struct NiObject {
    void** vtable;
    unsigned int m_uiRefCount;
    char pad0[4];
    BSFixedString m_kName;  // 0x10
};

struct NiNode;

struct NiObjectVTable {
    char pad0[0x20];
    NiNode* (*IsNode_2)(NiObject* self);  // 0x20
};

struct NiChildArray {
    void* vftable;
    NiObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

struct NiNode {
    void** vtable;
    char pad0[0x118];
    NiChildArray m_kChildren;  // 0x120
};

struct NiNodeVTable {
    char pad0[0x1f8];
    void (*DetachChildAt_2)(NiNode* self, unsigned int index);  // 0x1f8
};

extern "C" const char* BSFixedString_QString(BSFixedString* self);  // BSFixedString::QString  src: PDB 1.10.155

extern "C" const char str_Scb[];  // "Scb"
extern "C" const char str_FadeNode[];  // "FadeNode "

extern "C" char RemoveScabbard(NiNode* apNode)
{
    NiNode* node = apNode;
    if (node != nullptr)
    {
    restart:
        for (unsigned int i = 0; i < node->m_kChildren.m_usSize; ++i)
        {
            NiObject* child = node->m_kChildren.m_pBase[i];
            if (child == nullptr)
                continue;

            const char* name = BSFixedString_QString(&child->m_kName);
            if (name == nullptr)
                continue;

            if (_stricmp(name, str_Scb) == 0)
            {
                ((NiNodeVTable*)node->vtable)->DetachChildAt_2(node, i);
                return true;
            }
            if (_strnicmp(name, str_FadeNode, 9) == 0)
            {
                node = ((NiObjectVTable*)child->vtable)->IsNode_2(child);
                if (node != nullptr)
                    goto restart;
                break;
            }
        }
    }
    return false;
}
}   // namespace ns_RemoveScabbard

// @f4 0x1401cebf0  shared/misc/GlobalFunc.cpp:176
namespace ns_RunOnPreDisplayOnAllControllers {
struct NiRTTI;
struct NiNode;
struct NiSwitchNode;
struct NiAVObject;
struct NiTimeController;
struct NiExtraDataContainer;
struct NiCollisionObject;
struct NiUpdateData;

struct NiObject
{
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual NiAVObject* IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsBhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();

    uint32_t referenceCount;
};

struct NiTimeController : NiObject
{
    virtual void Start(float time);
    virtual void Stop();
    virtual void Update(NiUpdateData& updateData);
    virtual void SetTarget(NiAVObject* target);
    virtual bool IsTransformController() const;
    virtual bool IsVertexController() const;
    virtual float ComputeScaledTime(float time);
    virtual void OnPreDisplay();

    uint16_t flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    NiAVObject* target;
    NiTimeController* next;
};


struct NiAVObject : NiObject
{
    const void* name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType;
    int8_t meshLodFadeLevel;
    int8_t currentMeshLod;
    int8_t previousMeshLod;
};

struct ChildArray
{
    const void* vtable;
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t length;
};

struct NiNode : NiAVObject
{
    ChildArray children;
};

void RunOnPreDisplayOnAllControllers(NiAVObject* apObj)
{
    if (!apObj)
    {
        return;
    }
    for (NiTimeController* controller = apObj->controllers; controller; controller = controller->next)
    {
        controller->OnPreDisplay();
    }
    if (NiNode* node = apObj->IsNode())
    {
        for (uint32_t index = 0; index < node->children.length; ++index)
        {
            RunOnPreDisplayOnAllControllers(node->children.entries[index]);
        }
    }
}
}   // namespace ns_RunOnPreDisplayOnAllControllers

// @f4 0x1401ced80  shared/misc/GlobalFunc.cpp:528
namespace ns_TintScenegraph {
struct Object;
struct Arg;

// Captures by reference.  src: reasoned name
struct Pack {
    void** result;
    Arg* arg;
};

void BSVisit_TraverseScenegraphGeometries_lambda_96f0f7dd(Object* object, Pack* pack);

// Runs the worker with a cleared result slot.
void TintScenegraph(Object* apRoot, Arg* arg)
{
    void* result = 0;
    Pack pack = { &result, arg };
    BSVisit_TraverseScenegraphGeometries_lambda_96f0f7dd(apRoot, &pack);
}
}   // namespace ns_TintScenegraph

// @f4 0x1401cedc0  shared/misc/GlobalFunc.cpp:556
namespace ns_UnTintScenegraph {
class NiAVObject;
// UnTintScenegraph: starts a recursive walk of a scene object's tree (BSVisit_TraverseScenegraphGeometries_lambda_986b3433) with a fresh visitor, and returns
// the walk's answer. The visitor is a private stand-in: it holds no state (its work is inlined in the walk).

struct WalkVisitor
{
};

int BSVisit_TraverseScenegraphGeometries_lambda_986b3433(void* object, const WalkVisitor& visitor);   // the recursive walk

int UnTintScenegraph(NiAVObject* apRoot)
{
    return BSVisit_TraverseScenegraphGeometries_lambda_986b3433(apRoot, WalkVisitor());
}
}   // namespace ns_UnTintScenegraph

// @f4 0x1401cede0  shared/misc/GlobalFunc.cpp:573
namespace ns_GetTintColor {
uint64_t BSVisit_TraverseScenegraphGeometries_lambda_f103ab6d(uint64_t, uint64_t);

bool GetTintColor(uint64_t apRoot, uint64_t arColor)
{
    uint64_t outputValue1;
    outputValue1 = arColor;
    *reinterpret_cast<uint64_t*>(arColor) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arColor + 0x8) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = BSVisit_TraverseScenegraphGeometries_lambda_f103ab6d(apRoot, reinterpret_cast<uintptr_t>(&outputValue1));
    return static_cast<uint32_t>(callResult1) == 1;
}
}   // namespace ns_GetTintColor

// @f4 0x1401cee10  shared/misc/GlobalFunc.cpp:626
namespace ns_GetCollisionObjectIndexInSceneGraph {
class NiAVObject;
class bhkNPCollisionObject;
// Runs a type-11 search through bhkWorld_DoObjectRec with GetCollisionObjectIndex as the per-hit callback and returns the index it
// finds, or -1. The three flags become bits 0-2 of the query. Real name unknown.

struct SearchQuery
{
    void* unk00;            // 00
    uint32_t type;          // 08
    uint32_t unk0c;         // 0c
    uint32_t unk10;         // 10
    uint32_t unk14;         // 14
    void* target;           // 18
    uint32_t result;        // 20
    uint32_t unk24;         // 24
    uint32_t flags;         // 28
    uint32_t unk2c;         // 2c
    void* unk30;            // 30
    bool active;            // 38
};

void GetCollisionObjectIndex();
void bhkWorld_DoObjectRec(void* world, SearchQuery* query, void (*callback)());

int32_t GetCollisionObjectIndexInSceneGraph(NiAVObject* apRoot, bhkNPCollisionObject* apCollision, bool abIgnoreWeaponBone, bool abIgnoreFadeNodes, bool abIgnoreArrows)
{
    SearchQuery recData;
    recData.target = apCollision;
    recData.unk10 = 0;
    recData.type = 0xb;
    recData.active = true;
    recData.result = 0xffffffff;
    uint32_t flags = 0;
    if (abIgnoreWeaponBone)
        flags = 1;
    recData.flags = flags;
    if (abIgnoreFadeNodes)
        recData.flags |= 2;
    if (abIgnoreArrows)
        recData.flags |= 4;
    bhkWorld_DoObjectRec(apRoot, &recData, GetCollisionObjectIndex);
    return recData.result != 0xffffffff ? (int32_t)recData.result : -1;
}
}   // namespace ns_GetCollisionObjectIndexInSceneGraph

// @f4 0x1401cee90  shared/misc/GlobalFunc.cpp:679
namespace ns_GetCollisionObjectByIndexInSceneGraph {
// A task handed to the dispatcher.
struct Task
{
    void* object;             // 0x00
    uint32_t op;              // 0x08
    uint32_t pad0c;
    uint32_t value;           // 0x10
    void* result;             // 0x18
    uint32_t index;           // 0x20
    uint32_t pad24;
    uint32_t flags;           // 0x28
    uint32_t pad2c;
    uint32_t pad30;
    uint32_t pad34;
    uint8_t one;              // 0x38
};

extern "C" void bhkWorld_DoObjectRec(void* ctx, Task* task, void (*callback)());
extern "C" void GetCollisionObjectByIndex();

// Builds the task and runs it.
extern "C" void* GetCollisionObjectByIndexInSceneGraph(NiAVObject* apRoot, int32_t aiIndex, bool abIgnoreWeaponBone, bool abIgnoreFadeNodes, bool abIgnoreArrows)
{
    Task recData;
    recData.value = 0;
    recData.result = 0;
    recData.index = aiIndex;
    recData.op = 0xb;
    recData.one = 1;
    int32_t flags = 0;
    if (abIgnoreWeaponBone)
        flags = 1;
    recData.flags = flags;
    if (abIgnoreFadeNodes)
        recData.flags |= 2;
    if (abIgnoreArrows)
        recData.flags |= 4;
    bhkWorld_DoObjectRec(apRoot, &recData, &GetCollisionObjectByIndex);
    return recData.result;
}
}   // namespace ns_GetCollisionObjectByIndexInSceneGraph

// @f4 0x1401cef00  shared/misc/GlobalFunc.cpp:715
namespace ns_GetObjectCountInSceneGraph {
class NiNode;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
};


class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

private:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};


class NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t m_userData;
    float m_fFadeAmount;
    uint8_t m_eMultType;
    uint8_t m_cMeshLODFadingLevel;
    uint8_t m_ucCurrentMeshLODLevel;
    uint8_t m_ucPreviousMeshLODLevel;
};

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

private:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

// src: PC_PDB_2019 0x1401cef00
int GetObjectCountInSceneGraph(NiAVObject* apRoot, bool abIgnoreDecals, bool abIgnoreSkinnedDecals)
{
    int count = 0;
    if (apRoot) {
        if ((!abIgnoreDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Decal", 5))) &&
            (!abIgnoreSkinnedDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Skinned Decal", 5)))) {
            count = 1;
        }
        NiNode* node = apRoot->AsNode();
        if (node) {
            for (unsigned int index = 0; index < node->GetArrayCount(); ++index)
                count += GetObjectCountInSceneGraph(node->GetAt(index), abIgnoreDecals, abIgnoreSkinnedDecals);
        }
    }
    return count;
}
}   // namespace ns_GetObjectCountInSceneGraph

// @f4 0x1401cf010  shared/misc/GlobalFunc.cpp:791
extern bool RecurseAndGetObjectIndexInSceneGraph_NiAVObject_int(void *owner, const void *key, uint32_t *index,
                          bool firstOption, bool secondOption);

// src: reasoned optional index lookup with an invalid-index sentinel.
int32_t FindOptionalKeyIndex(void *owner, const void *key, bool firstOption,
                            bool secondOption) {
  uint32_t index = 0;
  if (RecurseAndGetObjectIndexInSceneGraph_NiAVObject_int(owner, key, &index, firstOption, secondOption))
    return static_cast<int32_t>(index);
  return -1;
}

// @f4 0x1401cf050  shared/misc/GlobalFunc.cpp:848
namespace ns_GetObjectByIndexInSceneGraph {
uint64_t RecurseAndGetObjectByIndexInSceneGraph(uint64_t, uint64_t);

uint64_t GetObjectByIndexInSceneGraph(uint64_t apRoot, uint64_t aiIndex)
{
    uint32_t iindex;
    if (!(static_cast<uint32_t>(aiIndex) != 0xffffffffu)) {
        return static_cast<uint64_t>(0);
    }
    iindex = static_cast<uint32_t>(aiIndex);
    const uint64_t callResult1 = RecurseAndGetObjectByIndexInSceneGraph(apRoot, reinterpret_cast<uintptr_t>(&iindex));
    return callResult1;
}
}   // namespace ns_GetObjectByIndexInSceneGraph

// @f4 0x1401cf080  shared/misc/GlobalFunc.cpp:869
namespace ns_GetGeometryCountInSceneGraph {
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

class NiTimeController;
class NiExtraDataContainer;
class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;  // +0x10
    NiTimeController* m_spControllers;  // +0x18
    NiExtraDataContainer* m_pkExtra;        // +0x20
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
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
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
}   // namespace ns_GetGeometryCountInSceneGraph

// @f4 0x1401cf1e0  shared/misc/GlobalFunc.cpp:953
bool RecurseAndGetGeometryIndexInSceneGraph_GlobalFunc(uint64_t object, void* context, uint32_t* count, uint8_t flags, uint8_t value, uint8_t input);

uint32_t GetGeometryIndexInSceneGraph_GlobalFunc(uint64_t object, void* context, uint8_t flags, uint8_t value, uint8_t input)
{
    uint32_t count = 0;
    return RecurseAndGetGeometryIndexInSceneGraph_GlobalFunc(object, context, &count, flags, value, input) ? count : -1;
}

// @f4 0x1401cf220  shared/misc/GlobalFunc.cpp:1021
bool RecurseAndGetGeometryIndexInSceneGraph_BSShaderProperty(uint64_t object, void* context, uint32_t* count, uint8_t flags, uint8_t value, uint8_t input);

uint32_t GetGeometryIndexInSceneGraph_BSShaderProperty(uint64_t object, void* context, uint8_t flags, uint8_t value, uint8_t input)
{
    uint32_t count = 0;
    return RecurseAndGetGeometryIndexInSceneGraph_BSShaderProperty(object, context, &count, flags, value, input) ? count : -1;
}

// @f4 0x1401cf260  shared/misc/GlobalFunc.cpp:1086
namespace ns_GetGeometryByIndexInSceneGraph {
uint64_t RecurseAndGetGeometryByIndexInSceneGraph(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t);

uint64_t GetGeometryByIndexInSceneGraph(uint64_t apRoot, uint64_t aiIndex, uint64_t abIgnoreDecals, uint64_t abRestrictToBlocks, uint64_t abIgnoreSkinnedDecals)
{
    uint32_t iindex;
    if (!(static_cast<uint32_t>(aiIndex) != 0xffffffffu)) {
        return static_cast<uint64_t>(0);
    }
    iindex = static_cast<uint32_t>(aiIndex);
    const uint64_t callResult1 = RecurseAndGetGeometryByIndexInSceneGraph(apRoot, reinterpret_cast<uintptr_t>(&iindex), abIgnoreDecals, abRestrictToBlocks, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(abIgnoreSkinnedDecals))));
    return callResult1;
}
}   // namespace ns_GetGeometryByIndexInSceneGraph

// @f4 0x1401cf2a0  shared/misc/GlobalFunc.cpp:1100
namespace ns_FindFirstNiTimeControllerRecurse {
// src: PC_PDB_2019 0x141ba6400
// src: RTTI
class NiNode;
// src: RTTI
class NiAVObject;

// src: PC_PDB_2019 0x141b97e00
class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual void GetRTTI();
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

extern NiRTTI NiTimeController_ms_RTTI;   // NiTimeController RTTI

// src: PC_PDB_2019 0x1401cf2a0
NiTimeController* FindFirstNiTimeControllerRecurse(NiAVObject* apObject)
{
    NiTimeController* pController = apObject->GetController(&NiTimeController_ms_RTTI);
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
                pController = FindFirstNiTimeControllerRecurse(pChild);
            }
        }
    }
    return pController;
}
}   // namespace ns_FindFirstNiTimeControllerRecurse

// @f4 0x1401cf330  shared/misc/GlobalFunc.cpp:1125
namespace ns_FindFirstNiCameraRecurse {
class NiNode;
struct NiRTTI {const char* name;const NiRTTI* base;};
extern const NiRTTI NiCamera_ms_RTTI;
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
template<class T>T* CameraCast(NiAVObject* object) {if(!object)return 0;return object->IsKindOf(&NiCamera_ms_RTTI)?static_cast<T*>(object):0;}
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
}   // namespace ns_FindFirstNiCameraRecurse

// @f4 0x1401cf520  shared/misc/GlobalFunc.cpp:393
namespace ns_NodeInFrustum {

bool BoundInFrustum_NiBound_NiCamera(NiBound* part);


// Reasoned: BoundInFrustum_NiBound_NiCamera of the object's part at 0xb0 (false without an object).
bool NodeInFrustum(NiAVObject* apObject)
{
    return apObject ? BoundInFrustum_NiBound_NiCamera(&apObject->m_kWorldBound) : false;
}
}   // namespace ns_NodeInFrustum

// @f4 0x1401cf540  shared/misc/GlobalFunc.cpp:406
namespace ns_BoundInFrustum {
class NiBound
{
public:
    float x;
    float y;
    float z;
    float radius;
};


extern uint32_t S19_GlobalFunc;
extern uint8_t cullPlanes[96];
extern uint32_t cullPlanes_m_uiActivePlanes;
extern uint32_t cullPlanes_m_uiBasePlaneStates;
extern NiCamera* plastCamera;
extern void* appTimer_uiLastTime;
extern void* ilasttime;
extern __m128 xmm_80000000800000008000000080000000;
extern float cullPlanes_planes[24];

void NiPlane_ctor(void* plane);
void NiFrustumPlanes_Set_NiCamera(void* planes, NiCamera const* camera);

// src: PC_PDB_2019 0x1401cf540
bool BoundInFrustum(NiBound const& aBound, NiCamera* apCamera)
{
    if (apCamera == 0)
        return false;

    uint32_t flags = S19_GlobalFunc;
    if ((flags & 1) == 0)
    {
        S19_GlobalFunc = flags | 1;
        uint8_t* plane = cullPlanes;
        for (int i = 5; i >= 0; --i)
        {
            NiPlane_ctor(plane);
            plane += 0x10;
        }
        cullPlanes_m_uiActivePlanes = 0x3f;
        cullPlanes_m_uiBasePlaneStates = 0x3f;
    }

    if (plastCamera != apCamera || ilasttime != appTimer_uiLastTime)
    {
        NiFrustumPlanes_Set_NiCamera(cullPlanes, apCamera);
        plastCamera = apCamera;
        ilasttime = appTimer_uiLastTime;
    }

    float radius = _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(aBound.radius), xmm_80000000800000008000000080000000));
    float y = aBound.y;
    float x = aBound.x;
    float z = aBound.z;

    const float* p = cullPlanes_planes;
    for (uint32_t i = 0; i < 6; ++i)
    {
        float value = x * p[0] + y * p[1] + z * p[2] - p[3];
        if (!(value > radius))
            return false;
        p += 4;
    }
    return true;
}
}   // namespace ns_BoundInFrustum

// @f4 0x1401cf680  shared/misc/GlobalFunc.cpp:473
namespace ns_PointInFrustum {
// src: modding community (NiBound: a sphere)
struct NiBound
{
    NiPoint3 center;
    float    radius;
};

bool BoundInFrustum_NiBound_NiCamera(const NiBound* bound, void* object);

// Whether the sphere at the centre with the radius touches the object (false without an object).
bool PointInFrustum(const NiPoint3* aTestLocation, NiCamera* apCamera, float afDistance)
{
    if (!apCamera)
        return false;
    NiBound bound;
    bound.center = *aTestLocation;
    bound.radius = afDistance;
    return BoundInFrustum_NiBound_NiCamera(&bound, apCamera);
}
}   // namespace ns_PointInFrustum

// @f4 0x1401cf7c0  shared/misc/GlobalFunc.cpp:1259
namespace ns_SetPhase {
struct NiTimeController
{
    std::aligned_storage<0x18, 8>::type controllerBase;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
};

struct SceneNode;
struct NiObjectNET
{
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual const SceneNode* AsNode() const;
    virtual SceneNode* AsNode();

    uint32_t m_uiRefCount;
    const char* m_kName;
    NiTimeController* m_spControllers;
};

struct SceneNode
{
    std::aligned_storage<0x128, 8>::type nodeState;
    NiObjectNET** children;
    uint16_t capacity;
    uint16_t childCount;
};

void SetPhase(const NiObjectNET* apObj, float afPhase)
{
    if (apObj)
    {
        for (NiTimeController* controller = apObj->m_spControllers; controller; controller = controller->m_spNext)
            controller->m_fPhase = afPhase;

        const SceneNode* node = apObj->AsNode();
        if (node)
        {
            for (uint32_t index = 0; index < node->childCount; ++index)
                SetPhase(node->children[index], afPhase);
        }
    }
}
}   // namespace ns_SetPhase

// @f4 0x1401cfa70  shared/misc/GlobalFunc.cpp:1287
bool GetLocationCellOrWorld_TESForm_TESObjectCELL(uint64_t apLocation, uint64_t arpCell, uint64_t arpWorld)
{
    *reinterpret_cast<uint64_t*>(arpCell) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arpWorld) = static_cast<uint64_t>(0);
    if (!(apLocation == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(apLocation + 0x1a);
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(value3)) != 0x4a)) {
            *reinterpret_cast<uint64_t*>(arpWorld) = apLocation;
            return static_cast<bool>(1);
        }
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(value3)) != 0x3f)) {
            *reinterpret_cast<uint64_t*>(arpCell) = apLocation;
            return static_cast<bool>(1);
        }
        return static_cast<bool>(0);
    }
    return static_cast<bool>(0);
}

// @f4 0x1401cfaa0  shared/misc/GlobalFunc.cpp:1313
struct GetLocationCell_Struct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x05];
};

extern "C" {
    void* TESWorldSpace_GetCellFromWorldCoord(void* self);
}

extern "C" void* GetLocationCell(GetLocationCell_Struct* self)
{
    if (!self)
    {
        return nullptr;
    }

    if (self->unk1a == 0x3f)
    {
        return self;
    }

    return TESWorldSpace_GetCellFromWorldCoord(self);
}

// @f4 0x1401cfb90  shared/misc/GlobalFunc.cpp:1405
namespace ns_CullChildMarkersOn3D_GlobalFunc {
class NiAVObject;
struct Argument {
  unsigned char value;
  void *data;
};

void BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_GlobalFunc(void *object, Argument *argument);

void CullChildMarkersOn3D_GlobalFunc(NiAVObject* ap3D, bool abCull) {
  Argument functor;
  functor.value = abCull;
  functor.data = nullptr;
  BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_GlobalFunc(ap3D, &functor);
}
}   // namespace ns_CullChildMarkersOn3D_GlobalFunc

// @f4 0x1401cfbe0  shared/misc/GlobalFunc.cpp:531
namespace ns_GlobalFunc_lambda_96f0f7dd_operator_call {
void* AllocateDefaultAlignedBytes(uint64_t size) throw();


struct SharedDataBlock {
    char pad00[0x10];
    RefCounted* type;     // 0x10
    char pad18[0x2c - 0x18];
    uint32_t values[4];                // 0x2c
};

struct BSEffectShaderData {
    char pad00[0x10];
    RefCounted* spBaseTexture;
};

struct BSShaderProperty {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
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
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetMaterialAlpha();
    virtual void QMaterialAlpha();
    virtual void GetRootName();
    virtual void ForEachTexture();
    virtual void QShader();
    virtual void ClearUnusedMaterialValues();
    virtual void ClarifyShader();
    virtual void GetBaseTexture();
    virtual void GetWaterFogPassList();
    virtual bool IsEnabled();         // 0x1d8
    char pad08[0x50 - 8];
    BSEffectShaderData* pEffectData;           // 0x50
};

struct Actor {
    char pad00[0x138];
    BSShaderProperty* user;   // 0x138
};

extern RefCounted* BSGraphics_gState_pDefaultTextureWhite_m_pObject;

SharedDataBlock* BSEffectShaderData_ctor(void* memory);
void SharedDataUser_SetBlock(BSShaderProperty* user, SharedDataBlock* block);

struct Functor {
    SharedDataBlock** block;    // 0x00
    uint32_t* values;              // 0x08

    int GlobalFunc_lambda_96f0f7dd_operator_call(Actor* actor);
};

int Functor::GlobalFunc_lambda_96f0f7dd_operator_call(Actor* apGeometry)
{
    BSShaderProperty* user = apGeometry->user;
    if (user && user->IsEnabled()) {
        BSEffectShaderData* typeRef = user->pEffectData;
        if (!typeRef || typeRef->spBaseTexture == BSGraphics_gState_pDefaultTextureWhite_m_pObject) {
            if (!*block) {
                void* memory = AllocateDefaultAlignedBytes(0x88);
                *block = memory ? BSEffectShaderData_ctor(memory) : 0;
                const uint32_t* v = values;
                SharedDataBlock* b = *block;
                b->values[0] = v[0];
                b->values[1] = v[1];
                b->values[2] = v[2];
                b->values[3] = v[3];
                RefCounted* newType = BSGraphics_gState_pDefaultTextureWhite_m_pObject;
                SharedDataBlock* cur = *block;
                RefCounted* old = cur->type;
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
    return BSVisit::Continue;
}
}   // namespace ns_GlobalFunc_lambda_96f0f7dd_operator_call

// @f4 0x1401cfcd0  shared/misc/GlobalFunc.cpp:558
namespace ns_GlobalFunc_lambda_986b3433_operator_call {
extern "C" void BSEffectShaderData_scalar_deleting_dtor(void* self, int32_t flag);
extern "C" void BSShaderProperty_ClearRenderPasses(void* self);
extern "C" void* BSGraphics_gState_pDefaultTextureWhite_m_pObject;

struct RefCounted {
    volatile long refCount;
};

struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    void* typeInfo;
};

struct Obj {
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
    Sub* unk50;
};

struct Container {
    uint8_t unk00[0x138];
    Obj* unk138;
};

extern "C" int32_t GlobalFunc_lambda_986b3433_operator_call(Container* self, Container* apGeometry)
{
    Obj* obj = apGeometry->unk138;
    if (obj == nullptr) {
        return BSVisit::Continue;
    }
    uint8_t al = (reinterpret_cast<uint8_t (*)(void*)>(obj->vtable[0x1d8 / 8]))(obj);
    if (al == 0) {
        return BSVisit::Continue;
    }
    Sub* sub = obj->unk50;
    if (sub == nullptr) {
        return BSVisit::Continue;
    }
    if (sub->typeInfo != BSGraphics_gState_pDefaultTextureWhite_m_pObject) {
        return BSVisit::Continue;
    }
    obj->unk2c = 0x7fffffff;
    if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(sub)->refCount) == 0) {
        Sub* sub2 = obj->unk50;
        if (sub2 != nullptr) {
            BSEffectShaderData_scalar_deleting_dtor(sub2, 1);
        }
    }
    obj->unk50 = nullptr;
    BSShaderProperty_ClearRenderPasses(obj);
    return BSVisit::Continue;
}
}   // namespace ns_GlobalFunc_lambda_986b3433_operator_call

// @f4 0x1401cfd50  shared/misc/GlobalFunc.cpp:565
namespace ns_GlobalFunc_lambda_986b3433_helper_func_cdecl {
extern void* BSGraphics_gState_pDefaultTextureWhite_m_pObject;

struct BSEffectShaderData
{
    volatile long refCount;           // 0x00
    char pad04[0xc];
    void* spBaseTexture;                       // 0x10
};

void BSEffectShaderData_scalar_deleting_dtor(BSEffectShaderData* p, uint32_t flags);

class BSShaderProperty
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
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
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetMaterialAlpha();
    virtual void QMaterialAlpha();
    virtual void GetRootName();
    virtual void ForEachTexture();
    virtual void QShader();
    virtual void ClearUnusedMaterialValues();
    virtual void ClarifyShader();
    virtual void GetBaseTexture();
    virtual void GetWaterFogPassList();
    virtual bool Check();            // 0x1d8
    char pad08[0x2c - 8];
    int32_t iLastRenderPassState;                    // 0x2c
    char pad30[0x50 - 0x30];
    BSEffectShaderData* pEffectData;         // 0x50

    void BSShaderProperty_ClearRenderPasses();
};

class BSGeometry
{
public:
    char pad00[0x138];
    BSShaderProperty* child;           // 0x138

    int GlobalFunc_lambda_986b3433_helper_func_cdecl();
};

int BSGeometry::GlobalFunc_lambda_986b3433_helper_func_cdecl()
{
    BSShaderProperty* c = child;
    if (c && c->Check())
    {
        BSEffectShaderData* s = c->pEffectData;
        if (s && s->spBaseTexture == BSGraphics_gState_pDefaultTextureWhite_m_pObject)
        {
            c->iLastRenderPassState = 0x7fffffff;
            if (_InterlockedDecrement(&s->refCount) == 0)
            {
                if (c->pEffectData)
                    BSEffectShaderData_scalar_deleting_dtor(c->pEffectData, 1);
            }
            c->pEffectData = 0;
            c->BSShaderProperty_ClearRenderPasses();
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_GlobalFunc_lambda_986b3433_helper_func_cdecl

// @f4 0x1401cfe70  shared/misc/GlobalFunc.cpp:603
namespace ns_GetCollisionObjectIndex {
// GetCollisionObjectIndex: no string or RTTI evidence identifies this routine, so it keeps
// its address as its name.  src: reasoned from the shape of the two call sites.

// A node in the intrusive chain returned by the holder's virtual accessor.
struct TypeDescriptor {
    void* reserved;
    TypeDescriptor* next;
};

extern "C" TypeDescriptor BSFadeNode_ms_RTTI;
extern "C" void* FixedStrings_strArrow;
extern "C" void* BSFixedString_QString(void* object);

// The polymorphic holder consulted through its third virtual slot.
struct NiAVObject {
    virtual void* first();
    virtual void* second();
    virtual TypeDescriptor* getTypeChain();
    char reserved[8];
    void* m_kName;
};

struct bhkNPCollisionObject {
    char reserved[0x10];
    NiAVObject* m_pkSceneObject;
};

struct ObjectRecData {
    char reserved0[0x10];
    uint32_t counter;
    char reserved14[4];
    void* watched;
    uint32_t snapshot;
    char reserved24[4];
    uint8_t flags;
};

void GetCollisionObjectIndex(bhkNPCollisionObject* apCollision, ObjectRecData* arData)
{
    if (arData->flags & 2) {
        NiAVObject* holder = apCollision->m_pkSceneObject;
        if (holder != nullptr) {
            TypeDescriptor* node = holder->getTypeChain();
            while (node != nullptr) {
                if (node == &BSFadeNode_ms_RTTI)
                    return;
                node = node->next;
            }
        }
    }

    if (arData->flags & 4) {
        if (NiAVObject* holder = apCollision->m_pkSceneObject) {
            if (BSFixedString_QString(&holder->m_kName) != nullptr) {
                if (apCollision->m_pkSceneObject->m_kName == FixedStrings_strArrow)
                    return;
            }
        }
    }

    if (apCollision == arData->watched)
        arData->snapshot = arData->counter;
    ++arData->counter;
}
}   // namespace ns_GetCollisionObjectIndex

// @f4 0x1401cff00  shared/misc/GlobalFunc.cpp:656
namespace ns_GetCollisionObjectByIndex {
struct TypeNode
{
    void* reserved;
    TypeNode* next;
};

// The object a candidate belongs to.
struct OwnerObject
{
    virtual void Reserved0();
    virtual void DeleteThis();
    virtual TypeNode* GetTypeChain();

    uint64_t reserved;
    uint64_t category;
};

struct Candidate
{
    uint64_t reserved0;
    uint64_t reserved1;
    OwnerObject* owner;

    void GetCollisionObjectByIndex(struct ObjectRecData* query);
};

// A query that counts candidates and remembers the one at a target position.
struct ObjectRecData
{
    uint8_t reserved0[0x10];
    uint32_t count;
    uint32_t reserved1;
    Candidate* match;
    uint32_t target;
    uint32_t reserved2;
    uint32_t flags;
};

extern TypeNode BSFadeNode_ms_RTTI;
extern uint64_t FixedStrings_strArrow;

void* BSFixedString_QString(void* object);

// Counts this candidate for the query unless the query's filters exclude it; stores it when it is at the target position.
void Candidate::GetCollisionObjectByIndex(ObjectRecData* arData)
{
    if (arData->flags & 2)
    {
        if (owner)
        {
            for (TypeNode* node = owner->GetTypeChain(); node; node = node->next)
            {
                if (node == &BSFadeNode_ms_RTTI)
                {
                    return;
                }
            }
        }
    }
    if (arData->flags & 4)
    {
        if (owner && BSFixedString_QString(&owner->category))
        {
            if (owner->category == FixedStrings_strArrow)
            {
                return;
            }
        }
    }
    uint32_t current = arData->count;
    if (current == arData->target)
    {
        arData->match = this;
    }
    arData->count = current + 1;
}
}   // namespace ns_GetCollisionObjectByIndex

// @f4 0x1401cff90  shared/misc/GlobalFunc.cpp:748
namespace ns_RecurseAndGetObjectIndexInSceneGraph {
class NiNode;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* IsNode();

    uint64_t unk008;
    BSFixedString m_name;   // +0x010
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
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
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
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
bool RecurseAndGetObjectIndexInSceneGraph(NiAVObject* apRoot, NiAVObject* apObject, int& ariIndex, bool abIgnoreDecals, bool abIgnoreSkinnedDecals)
{
    if (apRoot == apObject) {
        return true;
    }
    if (apRoot) {
        if ((!abIgnoreDecals || (apRoot->m_name.QString() && strncmp(apRoot->m_name.QString(), "Decal", 5) != 0))
            && (!abIgnoreSkinnedDecals || (apRoot->m_name.QString() && strncmp(apRoot->m_name.QString(), "Skinned Decal", 13) != 0))) {
            ++ariIndex;
        }
        NiNode* node = apRoot->IsNode();
        if (node) {
            for (unsigned int i = 0; i < node->m_children.GetSize(); ++i) {
                bool found = RecurseAndGetObjectIndexInSceneGraph(node->m_children.GetAt(i).m_pObject, apObject, ariIndex, abIgnoreDecals, abIgnoreSkinnedDecals);
                if (found) {
                    return found;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_RecurseAndGetObjectIndexInSceneGraph

// @f4 0x1401d00b0  shared/misc/GlobalFunc.cpp:811
namespace ns_RecurseAndGetObjectByIndexInSceneGraph {
// src: PC_PDB_2019 0x1401d00b0

class NiNode;


class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void* GetRTTI() const;
    virtual void* IsGeometry();
    virtual void* IsFadeNode();
    virtual NiNode* IsNode();

    uint32_t m_uiRefCount;          // +0x08
    BSFixedString m_kName;          // +0x10
    NiTimeController* m_spControllers;          // +0x18
    NiExtraDataContainer* m_pExtraDataList;         // +0x20
    NiNode* m_pkParent;             // +0x28
    NiTransform m_kLocal;           // +0x30
    NiTransform m_kWorld;           // +0x70
    NiBound m_kWorldBound;          // +0xb0
    NiTransform m_kPreviousWorld;   // +0xc0
    NiCollisionObject* m_spCollisionObject;      // +0x100
    uint64_t m_uFlags;              // +0x108
    uint64_t uiUserData;            // +0x110
    float fFadeAmount;              // +0x118
    uint8_t eMultType;              // +0x11c
    uint8_t cMeshLODFadingLevel;    // +0x11d
    uint8_t ucCurrentMeshLODLevel;  // +0x11e
    uint8_t ucPreviousMeshLODLevel; // +0x11f
};

class NiNode : public NiAVObject {
public:
    unsigned short GetArrayCount() const { return m_uiChildCount; }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_ppChildren[uiIndex]; }

    void* m_kChildrenVtable;          // +0x120
    NiAVObject** m_ppChildren;        // +0x128
    unsigned short m_uiCapacity;      // +0x130
    unsigned short m_uiChildCount;    // +0x132
};

NiAVObject* RecurseAndGetObjectByIndexInSceneGraph(NiAVObject* apRoot, int& ariIndex, bool abIgnoreDecals,
                                                   bool abIgnoreSkinnedDecals)
{
    if (!apRoot) {
        return 0;
    }

    if ((!abIgnoreDecals || (apRoot->m_kName.QString() && strncmp(apRoot->m_kName.QString(), "Decal", 5))) &&
        (!abIgnoreSkinnedDecals ||
         (apRoot->m_kName.QString() && strncmp(apRoot->m_kName.QString(), "Skinned Decal", 13)))) {
        if (ariIndex == 0) {
            return apRoot;
        }
        --ariIndex;
    }

    NiNode* pNode = apRoot->IsNode();
    if (pNode) {
        for (unsigned int i = 0; i < pNode->GetArrayCount(); ++i) {
            NiAVObject* pResult =
                RecurseAndGetObjectByIndexInSceneGraph(pNode->GetAt(i), ariIndex, abIgnoreDecals, abIgnoreSkinnedDecals);
            if (pResult) {
                return pResult;
            }
        }
    }
    return 0;
}
}   // namespace ns_RecurseAndGetObjectByIndexInSceneGraph

// @f4 0x1401d01e0  shared/misc/GlobalFunc.cpp:911
namespace ns_RecurseAndGetGeometryIndexInSceneGraph_GlobalFunc {
struct Collection;

struct NiAVObject
{
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Collection* Unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void* IsTriShape();

    uint8_t unk08[8];
    void* m_kName;
};

struct Collection
{
    uint8_t unk00[0x128];
    void** elements;
    uint8_t unk130[2];
    uint16_t count;
};

const char* BSFixedString_QString(void* source);

bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject* apRoot, NiAVObject* apObject, int& ariIndex, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals);

// src: PC_PDB_2019 0x1401d01e0
bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject* apRoot, NiAVObject* apObject, int& ariIndex, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals)
{
    if (apRoot == apObject)
        return true;
    if (!apRoot)
        return false;

    if (apRoot->IsTriShape())
    {
        if (!abIgnoreDecals || (BSFixedString_QString(&apRoot->m_kName) && strncmp(BSFixedString_QString(&apRoot->m_kName), "Decal", 5) != 0))
        {
            if (!abIgnoreSkinnedDecals || (BSFixedString_QString(&apRoot->m_kName) && strncmp(BSFixedString_QString(&apRoot->m_kName), "Skinned Decal", 13) != 0))
            {
                if (!abRestrictToBlocks || strncmp(BSFixedString_QString(&apRoot->m_kName), "Block (", 7) == 0)
                    ++ariIndex;
            }
        }
    }

    Collection* collection = apRoot->Unk20();
    if (!collection)
        return false;

    uint32_t index = 0;
    while (index < collection->count)
    {
        NiAVObject* element = reinterpret_cast<NiAVObject*>(collection->elements[index]);
        bool found = RecurseAndGetGeometryIndexInSceneGraph(element, apObject, ariIndex, abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals);
        if (found)
            return found;
        ++index;
    }
    return false;
}
}   // namespace ns_RecurseAndGetGeometryIndexInSceneGraph_GlobalFunc

// @f4 0x1401d0360  shared/misc/GlobalFunc.cpp:975
namespace ns_RecurseAndGetGeometryIndexInSceneGraph_BSShaderProperty {
class NiNode;
class BSGeometry;
class BSShaderProperty;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual void Pad3();
  virtual NiNode *IsNode();
  virtual void Pad5();
  virtual void Pad6();
  virtual void Pad7();
  virtual void Pad8();
  virtual void Pad9();
  virtual BSGeometry *IsGeometry();
  void *pad08;
};

class NiObjectNET : public NiObject {
public:
  BSFixedString name;
};

class NiAVObject : public NiObjectNET {
public:
};

class BSShaderProperty : public NiObject {
public:
};

class BSGeometry : public NiAVObject {
public:
  char pad18[0x138 - 0x18];
  BSShaderProperty *shaderProperty;
};

class NiNode : public NiAVObject {
public:
  char pad18[0x128 - 0x18];
  NiAVObject **children;
  unsigned short capacity;
  unsigned short size;
  NiAVObject *GetAt(unsigned int i) const { return children[i]; }
  unsigned short GetSize() const { return size; }
};

extern const NiRTTI BSLightingShaderProperty_ms_RTTI;
extern const NiRTTI BSGrassShaderProperty_ms_RTTI;

// src: PC_PDB_2019 0x1401d0360
bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *apRoot, BSShaderProperty *apShaderProperty, int &ariIndex,
                                            bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals)
{
  if (apRoot) {
    BSGeometry *pGeom = apRoot->IsGeometry();
    if (pGeom) {
      BSShaderProperty *pProp =
          (pGeom->shaderProperty && pGeom->shaderProperty->GetRTTI() == &BSLightingShaderProperty_ms_RTTI) ||
                  (pGeom->shaderProperty && pGeom->shaderProperty->GetRTTI() == &BSGrassShaderProperty_ms_RTTI)
              ? pGeom->shaderProperty
              : 0;
      if (pProp == apShaderProperty)
        return true;
      if ((!abIgnoreDecals || (apRoot->name.QString() && strncmp(apRoot->name.QString(), "Decal", 5))) &&
          (!abIgnoreSkinnedDecals ||
           (apRoot->name.QString() && strncmp(apRoot->name.QString(), "Skinned Decal", 13))) &&
          (!abRestrictToBlocks || !strncmp(apRoot->name.QString(), "Block (", 7)))
        ++ariIndex;
    }
    NiNode *pNode = apRoot->IsNode();
    if (pNode) {
      for (unsigned int i = 0; i < pNode->GetSize(); ++i) {
        bool bResult = RecurseAndGetGeometryIndexInSceneGraph(pNode->GetAt(i), apShaderProperty, ariIndex, abIgnoreDecals,
                                                              abRestrictToBlocks, abIgnoreSkinnedDecals);
        if (bResult)
          return bResult;
      }
    }
    return false;
  }
  return false;
}
}   // namespace ns_RecurseAndGetGeometryIndexInSceneGraph_BSShaderProperty

// @f4 0x1401d0530  shared/misc/GlobalFunc.cpp:1042
namespace ns_RecurseAndGetGeometryByIndexInSceneGraph {
struct BSFixedString {
    const char* pData;
};

const char* BSFixedString_QString(BSFixedString* name);

struct NiAVObject;

struct SceneNodeChildren {
    char pad_00[0x128];
    NiAVObject** children;
    char pad_130[2];
    uint16_t childCount;
};

struct NiAVObject {
    virtual void slot_00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void slot_18();
    virtual SceneNodeChildren* GetChildren();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void* GetShape();

    void* field_08;
    BSFixedString m_kName;
};

NiAVObject* RecurseAndGetGeometryByIndexInSceneGraph(NiAVObject* apRoot, int* ariIndex, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals)
{
    if (!apRoot)
        return 0;
    if (apRoot->GetShape()) {
        if (abIgnoreDecals) {
            if (!BSFixedString_QString(&apRoot->m_kName) || strncmp(BSFixedString_QString(&apRoot->m_kName), "Decal", 5) == 0)
                goto children;
        }
        if (abIgnoreSkinnedDecals) {
            if (!BSFixedString_QString(&apRoot->m_kName) || strncmp(BSFixedString_QString(&apRoot->m_kName), "Skinned Decal", 13) == 0)
                goto children;
        }
        if (abRestrictToBlocks) {
            if (strncmp(BSFixedString_QString(&apRoot->m_kName), "Block (", 7) != 0)
                goto children;
        }
        if (*ariIndex == 0)
            return apRoot;
        --*ariIndex;
    }
children:
    SceneNodeChildren* group = apRoot->GetChildren();
    if (group) {
        for (unsigned i = 0; i < group->childCount; ++i) {
            NiAVObject* child = group->children[i];
            NiAVObject* found = RecurseAndGetGeometryByIndexInSceneGraph(child, ariIndex, abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals);
            if (found)
                return found;
        }
    }
    return 0;
}
}   // namespace ns_RecurseAndGetGeometryByIndexInSceneGraph

// @f4 0x1401d0690  shared/misc/GlobalFunc.cpp:1194
extern "C" char NiParticleSystem_ms_RTTI;

struct SelfVtbl;

struct Self
{
    SelfVtbl* m_pVtbl;
    char pad008[0x194];
    unsigned char m_b19c;
};

struct SelfVtbl
{
    char pad000[0x10];
    void* (*m_pfn10)(Self* self);
};

int ResetParticleSystems(Self* self)
{
    if (self == NULL)
        return 0;
    void* p = self->m_pVtbl->m_pfn10(self);
    if (p == NULL)
        return 0;
    do
    {
        if (p == &NiParticleSystem_ms_RTTI)
        {
            self->m_b19c = 1;
            return 0;
        }
        p = *(void**)((char*)p + 8);
    } while (p != NULL);
    return 0;
}

// @f4 0x1401d0700  shared/misc/GlobalFunc.cpp:1496
namespace ns_GlobalFunc_lambda_fd467079_operator_call {
struct Value {
    uint64_t data[24];
};

struct Reader {
    uint64_t data[24];
};

struct lambda_fd467079604679cd9eea2070834c9966 {
    bool* result;
    Value* value;

    void operator()(const char* apBuffer, uint64_t aLength);
};

extern "C" void Json_Reader_ctor(Reader* reader);
extern "C" bool Json_Reader_parse_jsoncpp(Reader* reader, const char* begin, const char* end,
                              Value* value, bool collectComments);
extern "C" void Json_Reader_dtor(Reader* reader);

// src: PC_PDB_2019 0x1401d0700
void lambda_fd467079604679cd9eea2070834c9966::operator()(const char* apBuffer, uint64_t aLength)
{
    Reader kreader;
    Json_Reader_ctor(&kreader);

    char* end = const_cast<char*>(apBuffer) + aLength;
    *end = '\0';
    while (true) {
        int ch = static_cast<int>(static_cast<int8_t>(end[-1]));
        --end;
        if ((ch - 0x5d) & static_cast<int>(0xffffffdfu)) {
            if (end != apBuffer)
                continue;
            break;
        }
        ++end;
        bool collectComments = false;
        bool parsed = Json_Reader_parse_jsoncpp(&kreader, apBuffer, end, value, collectComments);
        *result = parsed;
        break;
    }

    Json_Reader_dtor(&kreader);
}
}   // namespace ns_GlobalFunc_lambda_fd467079_operator_call

// @f4 0x1401d07a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GlobalFunc_lambda_5d2eec91_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool GlobalFunc_lambda_5d2eec91_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_GlobalFunc_lambda_5d2eec91_operator_call

// @f4 0x1401d0820  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GlobalFunc_lambda_a552e173_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool GlobalFunc_lambda_a552e173_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_GlobalFunc_lambda_a552e173_operator_call

// @f4 0x1401d08b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GlobalFunc_lambda_3abe72d7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool GlobalFunc_lambda_3abe72d7_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_GlobalFunc_lambda_3abe72d7_operator_call

// @f4 0x1401d08d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GlobalFunc_lambda_3abe72d7_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool GlobalFunc_lambda_3abe72d7_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_GlobalFunc_lambda_3abe72d7_helper_func_cdecl

// @f4 0x1401d0960  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GlobalFunc_lambda_a3d253e7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GlobalFunc_lambda_a3d253e7_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_GlobalFunc_lambda_a3d253e7_operator_call

// @f4 0x1401d09b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GlobalFunc_lambda_a3d253e7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GlobalFunc_lambda_a3d253e7_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_GlobalFunc_lambda_a3d253e7_helper_func_cdecl

// @f4 0x1401d0a50  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_GlobalFunc {
struct TraversalVisitor;

int CullChildMarkersFunctor_operator_call_GlobalFunc(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_GlobalFunc(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = CullChildMarkersFunctor_operator_call_GlobalFunc(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_GlobalFunc(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_CullChildMarkersFunctor_GlobalFunc

// @f4 0x1401d0b20  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_EditorMarkerRemover {
struct TraversalVisitor;

int EditorMarkerRemover_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_EditorMarkerRemover(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = EditorMarkerRemover_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_EditorMarkerRemover(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_EditorMarkerRemover

// @f4 0x1401d0bf0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_BSGeometry {
struct SceneNode;
struct SceneGeometry;

// A scene-graph object with the type-cast virtuals at slots 4 (node) and 8 (geometry).
struct NiAVObject
{
	virtual void Unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk03();
	virtual SceneNode* AsNode();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual SceneGeometry* AsGeometry();
};

struct SceneObjectArray
{
	NiAVObject** m_data;
	unsigned short m_capacity;
	unsigned short m_size;
};

struct SceneNode
{
	void* m_vtable;
	unsigned long long m_unk008;
	unsigned long long m_unk010;
	unsigned long long m_unk018;
	unsigned long long m_unk020;
	unsigned long long m_unk028;
	unsigned long long m_unk030;
	unsigned long long m_unk038;
	unsigned long long m_unk040;
	unsigned long long m_unk048;
	unsigned long long m_unk050;
	unsigned long long m_unk058;
	unsigned long long m_unk060;
	unsigned long long m_unk068;
	unsigned long long m_unk070;
	unsigned long long m_unk078;
	unsigned long long m_unk080;
	unsigned long long m_unk088;
	unsigned long long m_unk090;
	unsigned long long m_unk098;
	unsigned long long m_unk0A0;
	unsigned long long m_unk0A8;
	unsigned long long m_unk0B0;
	unsigned long long m_unk0B8;
	unsigned long long m_unk0C0;
	unsigned long long m_unk0C8;
	unsigned long long m_unk0D0;
	unsigned long long m_unk0D8;
	unsigned long long m_unk0E0;
	unsigned long long m_unk0E8;
	unsigned long long m_unk0F0;
	unsigned long long m_unk0F8;
	unsigned long long m_unk100;
	unsigned long long m_unk108;
	unsigned long long m_unk110;
	unsigned long long m_unk118;
	unsigned long long m_unk120;
	SceneObjectArray m_children;
};

typedef int (*GeometryVisitor)(SceneGeometry* a_geometry);

// Visits every geometry under an object until the visitor returns 1.
int BSVisit_TraverseScenegraphGeometries_BSGeometry(NiAVObject* apAVObject, GeometryVisitor visitor)
{
	int result = 0;
	if (apAVObject)
	{
		SceneGeometry* geometry = apAVObject->AsGeometry();
		if (geometry)
		{
			result = visitor(geometry);
		}
		else
		{
			SceneNode* node = apAVObject->AsNode();
			if (node)
			{
				unsigned int count = node->m_children.m_size;
				for (unsigned int i = 0; i < count && result != 1; ++i)
				{
					NiAVObject* child = node->m_children.m_data[i];
					result = BSVisit_TraverseScenegraphGeometries_BSGeometry(child, visitor);
				}
			}
		}
	}
	return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_BSGeometry

// @f4 0x1401d0ca0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_96f0f7dd {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int GlobalFunc_lambda_96f0f7dd_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_96f0f7dd(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = GlobalFunc_lambda_96f0f7dd_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_96f0f7dd(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_96f0f7dd

// @f4 0x1401d0d60  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_986b3433 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int GlobalFunc_lambda_986b3433_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_986b3433(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = GlobalFunc_lambda_986b3433_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_986b3433(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_986b3433

// @f4 0x1401d0e20  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_f103ab6d {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int GlobalFunc_lambda_f103ab6d_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_f103ab6d(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = GlobalFunc_lambda_f103ab6d_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_f103ab6d(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_f103ab6d

// @f4 0x1401d0ef0  VC/xmemory0:907
void std_Wrap_alloc_std_allocator_char_destroy_char()
{
}

// @f4 0x1401d0f00  VC/xmemory0:621
// Does nothing (an empty override or callback).
void std_allocator_char_destroy_char()
{
}

// @f4 0x1401d0f10  VC/xmemory0:755
// Does nothing (an empty override or callback).
void std_allocator_traits_std_allocator_char_destroy_char()
{
}

// @f4 0x1401d0f20  VC/xmemory0:907
// Does nothing (an empty override or callback).
void std_Wrap_alloc_std_allocator_Json_Value_destroy_Json_Value_GlobalFunc()
{
}

// @f4 0x1401d0f30  VC/xmemory0:621
// Does nothing (an empty override or callback).
void std_allocator_Json_Value_destroy_Json_Value_GlobalFunc()
{
}

// @f4 0x1401d0f40  VC/xmemory0:755
// Does nothing (an empty override or callback).
void std_allocator_traits_std_allocator_Json_Value_destroy_Json_Value_GlobalFunc()
{
}

// @f4 0x1401d0f50  VC/xmemory0:907
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_Json_Reader_ErrorInfo_GlobalFunc()
{
}

// @f4 0x1401d0f60  VC/xmemory0:621
// Does nothing (an empty override or callback).
void std_allocator_Json_Reader_ErrorInfo_destroy_Json_Reader_ErrorInfo_GlobalFunc()
{
}

// @f4 0x1401d0f70  VC/xmemory0:755
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_Json_Reader_ErrorInfo_GlobalFunc()
{
}

// @f4 0x1401d0f80  VC/xmemory0:907
// Does nothing (an empty override or callback).
void std_Wrap_alloc_std_allocator_Json_Value_destroy_Json_Value_GlobalFunc_2()
{
}

// @f4 0x1401d0f90  VC/xmemory0:621
// Does nothing (an empty override or callback).
void std_allocator_Json_Value_destroy_Json_Value_GlobalFunc_2()
{
}

// @f4 0x1401d0fa0  VC/xmemory0:755
// Does nothing (an empty override or callback).
void std_allocator_traits_std_allocator_Json_Value_destroy_Json_Value_GlobalFunc_2()
{
}

// @f4 0x1401d0fb0  VC/xmemory0:907
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_Container_proxy()
{
}

// @f4 0x1401d0fc0  VC/xmemory0:621
// Does nothing (an empty override or callback).
void std_allocator_std_Container_proxy_destroy_std_Container_proxy()
{
}

// @f4 0x1401d0fd0  VC/xmemory0:755
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_Container_proxy()
{
}

// @f4 0x1401d0fe0  VC/xmemory0:907
namespace ns_std_Wrap_alloc_destroy_Json_Reader_ErrorInfo_GlobalFunc_2 {
extern void Json_Reader_ErrorInfo_dtor(void* value);

void std_Wrap_alloc_destroy_Json_Reader_ErrorInfo_GlobalFunc_2(void*, void* _Ptr)
{
    Json_Reader_ErrorInfo_dtor(_Ptr);
}
}   // namespace ns_std_Wrap_alloc_destroy_Json_Reader_ErrorInfo_GlobalFunc_2

// @f4 0x1401d0ff0  VC/xmemory0:621
namespace ns_std_allocator_Json_Reader_ErrorInfo_destroy_Json_Reader_ErrorInfo_GlobalFunc_2 {
extern void Json_Reader_ErrorInfo_dtor(void* value);

void std_allocator_Json_Reader_ErrorInfo_destroy_Json_Reader_ErrorInfo_GlobalFunc_2(void*, void* _Ptr)
{
    Json_Reader_ErrorInfo_dtor(_Ptr);
}
}   // namespace ns_std_allocator_Json_Reader_ErrorInfo_destroy_Json_Reader_ErrorInfo_GlobalFunc_2

// @f4 0x1401d1000  VC/xmemory0:755
namespace ns_std_allocator_traits_destroy_Json_Reader_ErrorInfo_GlobalFunc_2 {
extern void Json_Reader_ErrorInfo_dtor(void* value);

void std_allocator_traits_destroy_Json_Reader_ErrorInfo_GlobalFunc_2(void*, void* _Ptr)
{
    Json_Reader_ErrorInfo_dtor(_Ptr);
}
}   // namespace ns_std_allocator_traits_destroy_Json_Reader_ErrorInfo_GlobalFunc_2

// @f4 0x1401d1010  gamebryo/corelibs/nimain/nismartpointer.h:106
struct RefObject
{
    void* m_vtable;
    long m_refCount;
};

RefObject** NiPointer_NiAVObjectPalette_ctor(RefObject** slot, RefObject* object)
{
    *slot = object;
    if (object)
        _InterlockedIncrement(&object->m_refCount);
    return slot;
}

// @f4 0x1401d1030  gamebryo/corelibs/nimain/niflags.h:25
namespace ns_NiTFlags_unsigned_short_NiProperty_ctor {
struct Object
{
	unsigned short u0;
};


Object* NiTFlags_unsigned_short_NiProperty_ctor(Object* apThis)
{
	apThis->u0 = 0;
	return apThis;
}
}   // namespace ns_NiTFlags_unsigned_short_NiProperty_ctor

// @f4 0x1401d1040  VC/xmemory0:830
uint64_t std_Wrap_alloc_std_allocator_char_ctor(uint64_t value)
{
    return value;
}

// @f4 0x1401d1050  VC/xmemory0:830
// Returns the object itself.
void* std_Wrap_alloc_std_allocator_Json_Value_ctor(void* self) { return self; }

// @f4 0x1401d1060  VC/xmemory0:830
// Returns the object itself.
void* std_Wrap_alloc_std_allocator_std_Container_proxy_ctor(void* self) { return self; }

// @f4 0x1401d1070  VC/xmemory0:830
// Returns the object itself.
void* std_Wrap_alloc_std_allocator_Json_Reader_ErrorInfo_ctor(void* self) { return self; }

// @f4 0x1401d1080  VC/xmemory0:565
// Returns the object itself.
void* std_allocator_char_ctor(void* self) { return self; }

// @f4 0x1401d1090  VC/xmemory0:565
// Returns the object itself.
void* std_allocator_Json_Value_ctor(void* self) { return self; }

// @f4 0x1401d10a0  VC/xmemory0:565
// Returns the object itself.
void* std_allocator_std_Container_proxy_ctor(void* self) { return self; }

// @f4 0x1401d10b0  VC/xmemory0:565
// Returns the object itself.
void* std_allocator_Json_Reader_ErrorInfo_ctor(void* self) { return self; }

// @f4 0x1401d10c0  bsshader/shaders/BSEffectShaderData.h:70
namespace ns_BSEffectShaderData_ctor {
// src: PC_PDB_2019 0x1401d10c0 (declaration types; members are read and written at byte offsets)

uint64_t BSEffectShaderData_ctor(uint8_t* self)
{
    *(uint32_t*)(self) = 0;
    *(uint64_t *)&((fields::BSEffectShaderData *)self)->pNodeFilterFunction = (uint64_t)0;
    *(uint64_t *)&((fields::BSEffectShaderData *)self)->spBaseTexture_m_pObject = (uint64_t)0;
    *(uint64_t *)&((fields::BSEffectShaderData *)self)->spPaletteTexture_m_pObject = (uint64_t)0;
    *(uint64_t *)&((fields::BSEffectShaderData *)self)->spBlockOutTexture_m_pObject = (uint64_t)0;
    ((uint64_t*)(self + 0x28))[0] = (uint64_t)3;
    *(uint64_t*)(self + 0x30) = (uint64_t)0;
    *(uint64_t*)(self + 0x38) = (uint64_t)0;
    *(uint64_t*)(self + 0x40) = (uint64_t)0;
    *(uint32_t *)&((fields::BSEffectShaderData *)self)->RimColor_a = 0;
    *(uint32_t *)&((fields::BSEffectShaderData *)self)->fVOffset = 0;
    *(uint32_t*)(self + 0x80) = 0;
    *(uint32_t *)&((fields::BSEffectShaderData *)self)->fBaseFillScale = 0x3f800000;
    *(uint32_t *)&((fields::BSEffectShaderData *)self)->fBaseFillAlpha = 0x3f800000;
    *(uint64_t*)(self + 0x54) = (uint64_t)0x3f800000;
    *(uint32_t *)&((fields::BSEffectShaderData *)self)->fUScale = 0x3f800000;
    *(uint32_t *)&((fields::BSEffectShaderData *)self)->fVScale = 0x3f800000;
    *(uint64_t*)(self + 0x68) = (uint64_t)0x3f800000;
    *(uint32_t *)&((fields::BSEffectShaderData *)self)->eSrcBlend = 6;
    *(uint32_t *)&((fields::BSEffectShaderData *)self)->eDestBlend = 7;
    *(uint64_t*)(self + 0x78) = (uint64_t)1;
    return (uint64_t)self;
}
}   // namespace ns_BSEffectShaderData_ctor

// @f4 0x1401d1140  shared/misc/GlobalFunc.cpp:1368
struct CullChildMarkersFunctor;

struct CullChildMarkersFunctor
{
	unsigned char bCull;
	char pad01[0x7];
	unsigned __int64 pFadeNode;
};

CullChildMarkersFunctor* CullChildMarkersFunctor_ctor(CullChildMarkersFunctor* apThis, bool auiArg1)
{
	apThis->bCull = (unsigned char)auiArg1;
	apThis->pFadeNode = 0;
	return apThis;
}

// @f4 0x1401d1150  shared/misc/GlobalFunc.cpp:216
namespace ns_EditorMarkerRemover_ctor {
extern uint8_t NiControllerManager_ms_RTTI;

struct NiAVObject {
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    long m_uiRefCount;
};

struct LookupResult {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    NiAVObject* found;
};

struct EditorMarkerRemover {
    NiAVObject* spPalette;
    NiAVObject* spRoot;
};

LookupResult* NiObjectNET_GetController(NiAVObject* key, void* data);

EditorMarkerRemover* EditorMarkerRemover_ctor(EditorMarkerRemover* target, NiAVObject* __restrict apObject)
{
    target->spPalette = 0;
    (&target->spRoot)[0] = apObject;
    if (apObject != 0)
        _InterlockedIncrement(&apObject->m_uiRefCount);

    LookupResult* result = NiObjectNET_GetController(apObject, &NiControllerManager_ms_RTTI);
    if (result != 0) {
        NiAVObject* value = result->found;
        NiAVObject* previous = target->spPalette;
        if (previous != value) {
            if (value != 0)
                _InterlockedIncrement(&value->m_uiRefCount);
            target->spPalette = value;
            if (previous != 0 && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
                previous->DeleteThis();
        }
    }
    return target;
}
}   // namespace ns_EditorMarkerRemover_ctor

// @f4 0x1401d11c0  gamebryo/corelibs/nimain/NiAlphaProperty.inl:18
namespace ns_NiAlphaProperty_ctor {
struct NiAlphaProperty
{
	void** pVtable;
	char pad08[0x20];
	volatile unsigned short u28;
	volatile unsigned char u2a;
};
extern void* NiAlphaProperty_vftable[];
void NiObjectNET_ctor(NiAlphaProperty* apThis);

NiAlphaProperty* NiAlphaProperty_ctor(NiAlphaProperty* apThis)
{
	NiObjectNET_ctor(apThis);
	apThis->pVtable = NiAlphaProperty_vftable;
	apThis->u28 = 0xec;
	apThis->u2a = 0;
	return apThis;
}
}   // namespace ns_NiAlphaProperty_ctor

// @f4 0x1401d11f0  gamebryo/corelibs/nimain/NiFrustumPlanes.inl:19
namespace ns_NiFrustumPlanes_ctor {
uint64_t NiPlane_ctor(uint64_t);

uint64_t NiFrustumPlanes_ctor(NiFrustumPlanes* self)
{
    uint64_t loopValue1 = reinterpret_cast<uint64_t>(self);
    uint32_t loopValue2 = 5;
    do {
        NiPlane_ctor(loopValue1);
        loopValue1 = (loopValue1 + 16);
        loopValue2 = (loopValue2 - 1);
    } while (static_cast<int32_t>(loopValue2) >= 0);
    self->m_uiActivePlanes = 0x3f;
    self->m_uiBasePlaneStates = 0x3f;
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_NiFrustumPlanes_ctor

// @f4 0x1401d1270  gamebryo/corelibs/nimain/NiProperty.inl:18
namespace ns_NiProperty_ctor {
extern char NiProperty_vftable;

void NiObjectNET_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* NiProperty_ctor(VtableObject* object)
{
    NiObjectNET_ctor(object);
    object->vtable = &NiProperty_vftable;
    return object;
}
}   // namespace ns_NiProperty_ctor

// @f4 0x1401d12c0  VC/deque:883
namespace ns_std_Deque_alloc_dtor_Value {
namespace std
{
    struct _Container_proxy;

    struct __declspec(dllimport) _Container_base12
    {
        ~_Container_base12() throw();
        void _Orphan_all();
        _Container_proxy* _Myproxy;
    };
}

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeContainerProxy(void* proxy)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, proxy, false);
}

void std_Deque_alloc_dtor_Value(std::_Container_base12* container)
{
    container->_Orphan_all();
    FreeContainerProxy(container->_Myproxy);
    container->_Myproxy = 0;
    container->~_Container_base12();
}
}   // namespace ns_std_Deque_alloc_dtor_Value

// @f4 0x1401d1320  VC/deque:883
namespace ns_std_Deque_alloc_dtor_Reader {
namespace std {
struct __declspec(dllimport) _Container_base12
{
    void _Orphan_all();
    ~_Container_base12();
};
}

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

struct Object : std::_Container_base12
{
    void* buffer;
};

void std_Deque_alloc_dtor_Reader(Object* collection)
{
    collection->_Orphan_all();
    void* buffer = collection->buffer;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
    collection->buffer = 0;
    collection->_Container_base12::~_Container_base12();
}
}   // namespace ns_std_Deque_alloc_dtor_Reader

// @f4 0x1401d13a0  VC/xstring:963
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct String {
    union {
        char buf[16];
        char* ptr;
    };
    uint64_t size;
    uint64_t capacity;

    void std_basic_string_char_std_char_traits_char_std_allocator_char_dtor();
};

void String::std_basic_string_char_std_char_traits_char_std_allocator_char_dtor()
{
    if (capacity >= 16) {
        char* p = ptr;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(p, false);
    }
    capacity = 15;
    size = 0;
    buf[0] = 0;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_dtor

// @f4 0x1401d1410  VC/deque:1221
namespace ns_std_deque_Json_Value_std_allocator_Json_Value_dtor {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void std_deque_Json_Value_std_allocator_Json_Value_Tidy(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* proxy, bool aligned);

namespace std {
struct _Container_base12 {
    void __declspec(dllimport) _Orphan_all();
    __declspec(dllimport) ~_Container_base12();
    void* _Myproxy;
};
}

void std_deque_Json_Value_std_allocator_Json_Value_dtor(std::_Container_base12* container)
{
    std_deque_Json_Value_std_allocator_Json_Value_Tidy(container);
    container->_Orphan_all();
    void* proxy = container->_Myproxy;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, proxy, false);
    container->_Myproxy = 0;
    container->~_Container_base12();
}
}   // namespace ns_std_deque_Json_Value_std_allocator_Json_Value_dtor

// @f4 0x1401d1500
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

struct ObservedLayout1 {
    uint8_t unknown0[16];
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

void BSEffectShaderData_dtor(const ObservedLayout1* typed1)
{
    const uint64_t value131 = typed1->field20;
    if (!(value131 == 0)) {
        const uint32_t atomicValue221 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue221 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface_1f*>(value131)->Invoke();
        }
    }
    const uint64_t value341 = typed1->field18;
    if (!(value341 == 0)) {
        const uint32_t atomicValue431 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
        if (!(atomicValue431 != 0)) {
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<DispatchInterface_34*>(value341)->Invoke();
        }
    }
    const uint64_t value551 = typed1->field10;
    if (!(value551 == 0)) {
        const uint32_t atomicValue641 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value551)->value));
        if (!(atomicValue641 != 0)) {
            const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value551);
            reinterpret_cast<DispatchInterface_49*>(value551)->Invoke();
        }
    }
}

// @f4 0x1401d1560
namespace ns_EditorMarkerRemover_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; EditorMarkerRemover_dtor releases both, the second first.
struct EditorMarkerRemover
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void EditorMarkerRemover_dtor();
};

void EditorMarkerRemover::EditorMarkerRemover_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_EditorMarkerRemover_dtor

// @f4 0x1401d15b0
namespace ns_Json_Reader_ErrorInfo_dtor {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

struct ErrorInfo
{
    uint64_t unk00;
    uint64_t token__start_;
    uint64_t token__end_;
    void* message___Bx__Ptr;
    uint64_t unk20;
    void* message___Mysize;
    uint64_t message___Myres;
};

void Json_Reader_ErrorInfo_dtor(ErrorInfo* holder)
{
    if (holder->message___Myres >= 0x10)
    {
        void* buffer = holder->message___Bx__Ptr;

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
    }

    holder->message___Myres = 0xf;
    holder->message___Mysize = 0;
    *(uint8_t*)&holder->message___Bx__Ptr = 0;
}
}   // namespace ns_Json_Reader_ErrorInfo_dtor

// @f4 0x1401d1640
namespace ns_Json_Reader_dtor {
extern "C" void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
extern "C" void std_deque_Json_Value_std_allocator_Json_Value_dtor(void* self);
extern "C" void std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_dtor(void* self);

extern BSSpinLock MemoryManager_Instance_uiinitFence;

extern MemoryManager MemoryManager_Instance_cbuffer;

// Small-string storage shared by the two text members.
union StringData {
    char buf[16];
    void* block;
};

struct Text {
    StringData data;
    uint64_t size;
    uint64_t capacity;
};

// The owner of the text members and of the two containers that precede them.
struct Reader {
    char container0[0x28];
    char container1[0x28];
    Text document_;
    char unknown[0x28];
    Text commentsBefore_;
};

void Json_Reader_dtor(Reader* self)
{
    if (self->commentsBefore_.capacity >= 0x10) {
        void* block = self->commentsBefore_.data.block;
        if (MemoryManager_Instance_uiinitFence.owningThread != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }
    self->commentsBefore_.capacity = 0xf;
    self->commentsBefore_.size = 0;
    self->commentsBefore_.data.buf[0] = 0;
    if (self->document_.capacity >= 0x10) {
        void* block = self->document_.data.block;
        if (MemoryManager_Instance_uiinitFence.owningThread != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }
    self->document_.capacity = 0xf;
    self->document_.size = 0;
    self->document_.data.buf[0] = 0;
    std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_dtor(&self->container1);
    std_deque_Json_Value_std_allocator_Json_Value_dtor(self);
}
}   // namespace ns_Json_Reader_dtor

// @f4 0x1401d1720  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiAVObjectPalette_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x1401d17b0  shared/misc/GlobalFunc.cpp:1371
namespace ns_CullChildMarkersFunctor_operator_call_GlobalFunc {


struct NiAVObject
{
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual NiSwitchNode* IsSwitchNode();
    virtual NiAVObject* IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsBhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void ApplyLocalTransformToWorld();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool culled);

    uint32_t referenceCount;
    FixedString name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    uint64_t flags;
};

struct MarkerCullVisitor
{
    bool culled;
    NiAVObject* fadeRoot;
};

const char* BSFixedString_QString(const FixedString* name);
const char* BSstristr_BGSModelMaterialSwap(const char* text, const char* substring);

uint32_t CullChildMarkersFunctor_operator_call_GlobalFunc(MarkerCullVisitor* visitor, NiAVObject* apObject)
{
    const uint64_t fadeVisibilityFlag = 1ull << 30;
    if (apObject)
    {
        if (!visitor->fadeRoot)
        {
            visitor->fadeRoot = ((static_cast<uint8_t>(apObject->flags >> 14) & uint8_t(1)) == uint8_t(1)) ? apObject->IsFadeNode() : nullptr;
        }

        const char* name = BSFixedString_QString(&apObject->name);
        if (name && *name &&
            (BSstristr_BGSModelMaterialSwap(name, "EditorMarker") ||
             BSstristr_BGSModelMaterialSwap(name, "LRTMarker") ||
             BSstristr_BGSModelMaterialSwap(name, "AnimInteractionMarker") ||
             BSstristr_BGSModelMaterialSwap(name, "FurnitureMarker")))
        {
            apObject->SetAppCulled(visitor->culled);
            if (visitor->fadeRoot)
            {
                visitor->fadeRoot->flags &= ~fadeVisibilityFlag;
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_CullChildMarkersFunctor_operator_call_GlobalFunc

// @f4 0x1401d18a0  shared/misc/GlobalFunc.cpp:281
namespace ns_EditorMarkerRemover_operator_call {
class NiAVObject;
class NiNode;

struct BSFixedString
{
	char data[0x18];
};

class NiAVObject
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void UpdateControllers();
	virtual void PerformOp();
	virtual void AttachProperty();
	virtual void SetMaterialNeedsUpdate();
	virtual void SetDefaultMaterialNeedsUpdateFlag();
	virtual void SetAppCulled(unsigned char);
	char pad08[0x8];
	BSFixedString m_kName;
	NiNode* m_pkParent;
};

class NiNode
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void UpdateControllers();
	virtual void PerformOp();
	virtual void AttachProperty();
	virtual void SetMaterialNeedsUpdate();
	virtual void SetDefaultMaterialNeedsUpdateFlag();
	virtual void SetAppCulled();
	virtual void GetObjectByName();
	virtual void SetSelectiveUpdateFlags();
	virtual void UpdateDownwardPass();
	virtual void UpdateSelectedDownwardPass();
	virtual void UpdateRigidDownwardPass();
	virtual void UpdateWorldBound();
	virtual void UpdateWorldData();
	virtual void UpdateTransformAndBounds();
	virtual void UpdateTransforms();
	virtual void PreAttachUpdate();
	virtual void PostAttachUpdate();
	virtual void OnVisible();
	virtual void AttachChild();
	virtual void InsertChildAt();
	virtual void V60();
	virtual void V61(NiAVObject*);
};

extern unsigned char bLoadMarkers_uValue_str;
extern unsigned char bShowMarkersGame_uValue_str;
extern char str_EditorMarker[];
unsigned __int64 BSFixedString_QString(void*);
unsigned __int64 BSstristr_BGSModelMaterialSwap(unsigned __int64, void*);

unsigned int EditorMarkerRemover_operator_call(void*, NiAVObject* apObject)
{
	unsigned __int64 k102 = BSFixedString_QString(&apObject->m_kName);
	unsigned __int64 v1;
	v1 = k102;
	if (k102)
	{
	unsigned __int64 k103 = BSFixedString_QString(&apObject->m_kName);
	unsigned __int64 bGSModelMaterialSwap = BSstristr_BGSModelMaterialSwap(k103, str_EditorMarker);
	if (bGSModelMaterialSwap)
	{
	if (bLoadMarkers_uValue_str)
	{
	apObject->SetAppCulled(!bShowMarkersGame_uValue_str);
	return BSVisit::SkipChildren;
	}
	NiNode* p282 = apObject->m_pkParent;
	if (p282)
	{
	p282->V61(apObject);
	}
	return BSVisit::SkipChildren;
	}
	v1 = bGSModelMaterialSwap;
	}
	return BSVisit::Continue;
}
}   // namespace ns_EditorMarkerRemover_operator_call

// @f4 0x1401d1940
namespace ns_BSEffectShaderData_scalar_deleting_dtor {
struct BSEffectShaderData;
struct NiTexture;
struct NiRefObject;
struct Object4;

struct BSEffectShaderData
{
    uint8_t pad0[0x10];
    Object4* spBaseTexture; // +0x10
    NiRefObject* spPaletteTexture; // +0x18
    NiTexture* spBlockOutTexture; // +0x20
};

struct NiTexture
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSEffectShaderData_scalar_deleting_dtor(BSEffectShaderData* apArg1, int apArg2)
{
    if (apArg1->spBlockOutTexture != 0)
    {
        NiTexture* value = apArg1->spBlockOutTexture;
        long count0 = _InterlockedDecrement((long*)&apArg1->spBlockOutTexture->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spPaletteTexture != 0)
    {
        NiRefObject* value2 = apArg1->spPaletteTexture;
        if (_InterlockedDecrement((long*)&apArg1->spPaletteTexture->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    if (apArg1->spBaseTexture != 0)
    {
        Object4* value3 = apArg1->spBaseTexture;
        if (_InterlockedDecrement((long*)&apArg1->spBaseTexture->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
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
}   // namespace ns_BSEffectShaderData_scalar_deleting_dtor

// @f4 0x1401d19e0
namespace ns_Json_Reader_ErrorInfo_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void Json_Reader_ErrorInfo_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Json_Reader_ErrorInfo_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Json_Reader_ErrorInfo_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_Json_Reader_ErrorInfo_scalar_deleting_dtor

// @f4 0x1401d1a40
namespace ns_NiAlphaProperty_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void NiObjectNET_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NiAlphaProperty_scalar_deleting_dtor(void* object, uint32_t flags)
{
    NiObjectNET_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_NiAlphaProperty_scalar_deleting_dtor

// @f4 0x1401d1aa0
namespace ns_NiProperty_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void NiObjectNET_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NiProperty_scalar_deleting_dtor(void* object, uint32_t flags)
{
    NiObjectNET_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_NiProperty_scalar_deleting_dtor

// @f4 0x1401d1bd0  gamebryo/corelibs/nimain/NiFrustumPlanes.inl:40
// Returns the address of an element in a 16-byte-strided array rooted at base.
char* NiFrustumPlanes_GetPlane(char* base, uint32_t index)
{
    return base + (uint64_t)index * 16;
}

// @f4 0x1401d1be0  gamebryo/corelibs/nimain/NiAlphaProperty.h:37
namespace ns_NiAlphaProperty_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiAlphaProperty_ms_RTTI;

class NiAlphaProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiAlphaProperty::GetRTTI() const
{
    return &NiAlphaProperty_ms_RTTI;
}
}   // namespace ns_NiAlphaProperty_GetRTTI

// @f4 0x1401d1bf0  gamebryo/corelibs/nimain/NiProperty.h:23
namespace ns_NiProperty_GetRTTI {
extern const NiRTTI NiProperty_ms_RTTI;

class NiProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

const NiRTTI* NiProperty::GetRTTI() const
{
    return &NiProperty_ms_RTTI;
}
}   // namespace ns_NiProperty_GetRTTI

// @f4 0x1401d1c00  gamebryo/corelibs/nimain/NiBound.inl:52
// A four-component float record; only the fourth component is read here.
struct FloatRecord {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
};

// Returns the fourth float component of the record.
float NiBound_GetRadius(FloatRecord* record)
{
    return record->unk0C;
}

// @f4 0x1401d1c10  gamebryo/corelibs/nianimation/NiTextKey.inl:31
namespace ns_NiTextKey_GetText {
struct NiTextKey {
    uint64_t unk00;
    uint8_t unk08;
    void* GetText();
};

void* NiTextKey::GetText() {
    return &unk08;
}
}   // namespace ns_NiTextKey_GetText

// @f4 0x1401d1c20  gamebryo/corelibs/nianimation/NiControllerSequence.inl:172
struct NiControllerSequence {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t unk18;
    uint64_t m_pkInterpArray;
    uint64_t m_pkIDTagArray;
    uint64_t unk30;
    NiTextKeyExtraData* m_spTextKeys;
    NiTextKeyExtraData* GetTextKeys();
};

NiTextKeyExtraData* NiControllerSequence::GetTextKeys() {
    return m_spTextKeys;
}

// @f4 0x1401d1c30  gamebryo/corelibs/nianimation/NiTextKey.inl:26
namespace ns_NiTextKey_GetTime {
struct NiTextKey {
    float m_fTime;
    float GetTime();
};

float NiTextKey::GetTime() {
    return m_fTime;
}
}   // namespace ns_NiTextKey_GetTime

// @f4 0x1401d1c40  shared/misc/GlobalFunc.h:547
namespace ns_FixedStrings_QArrow {
// src: reasoned name

extern unsigned char FixedStrings_strArrow[];

void* FixedStrings_QArrow()
{
    return FixedStrings_strArrow;
}
}   // namespace ns_FixedStrings_QArrow

// @f4 0x1401d1c50  bsshader/shaders/BSEffectShaderData.h:74
namespace ns_BSEffectShaderData_QBaseTexture {
class NiTexture;
struct BSEffectShaderData {
    uint64_t unk00;
    uint64_t pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* QBaseTexture();
};

NiTexture* BSEffectShaderData::QBaseTexture() {
    return spBaseTexture;
}
}   // namespace ns_BSEffectShaderData_QBaseTexture

// @f4 0x1401d1c60  bsmain/BSXFlags.h:112
struct BSXFlags
{
    uint32_t BSXFlags_QEditorMarker() const;

    uint8_t unk00[0x18];
    uint32_t unkBits : 5; // 0x18
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t BSXFlags::BSXFlags_QEditorMarker() const
{
    return flag;
}

// @f4 0x1401d1c70  bsshader/BSShaderProperty.h:423
namespace ns_BSShaderProperty_QEffectShaderData {
class BSEffectShaderData;
struct BSShaderProperty {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList;
    uint64_t kDebugRenderPassList;
    uint64_t pFadeNode;
    BSEffectShaderData* pEffectData;
    const BSEffectShaderData* QEffectShaderData();
};

const BSEffectShaderData* BSShaderProperty::QEffectShaderData() {
    return pEffectData;
}
}   // namespace ns_BSShaderProperty_QEffectShaderData

// @f4 0x1401d1c80  bsshader/shaders/BSEffectShaderData.h:115
namespace ns_BSEffectShaderData_QFillColor {
struct BSEffectShaderData {
    uint64_t unk00;
    uint64_t pNodeFilterFunction;
    uint64_t spBaseTexture;
    uint64_t spPaletteTexture;
    uint64_t spBlockOutTexture;
    uint32_t eTextureClampMode;
    uint8_t unk2C;
    void* QFillColor();
};

void* BSEffectShaderData::QFillColor() {
    return &unk2C;
}
}   // namespace ns_BSEffectShaderData_QFillColor

// @f4 0x1401d1c90  bssystem/BSSystemFile.h:124
extern "C" {

    int32_t BSSystemFile_DoRead();
}

void BSSystemFile_Read(int32_t* out_val) {
    int32_t result = BSSystemFile_DoRead();


    out_val[0] &= 0x80000000;


    out_val[0] |= result;
}

// @f4 0x1401d1d20  gamebryo/corelibs/nimain/NiAlphaProperty.inl:29
void NiAlphaProperty_SetAlphaBlending(void* alphaProperty, bool enabled)
{
    char* property = static_cast<char*>(alphaProperty);
    uint16_t& flags = *reinterpret_cast<uint16_t*>(property + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1;
}

// @f4 0x1401d1d40  gamebryo/corelibs/nimain/NiAlphaProperty.inl:66
extern "C" void NiAlphaProperty_SetAlphaTesting(void* rcx, uint8_t r8)
{
    uint16_t* target = (uint16_t*)((uint8_t*)rcx + 0x28);

    if (r8 != 0)
    {
        *target |= 0x200;
    }
    else
    {
        *target &= 0xfdff;
    }
}

// @f4 0x1401d1d60  bsshader/shaders/BSEffectShaderData.h:79
struct RefCountedObject
{
    virtual void unk00();
    virtual void unk08() = 0;

    long refCount;
    uint32_t unk0c;
};

struct RefHolder1d1d60
{
    uint64_t unk00;
    uint64_t unk08;
    RefCountedObject* target;
};

void BSEffectShaderData_SetBaseTexture(RefHolder1d1d60* holder, RefCountedObject* incoming)
{
    RefCountedObject* previous = holder->target;

    if (previous != incoming)
    {
        if (incoming != nullptr)
            _InterlockedIncrement(&incoming->refCount);

        holder->target = incoming;

        if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }
}

// @f4 0x1401d1d90  gamebryo/corelibs/nimain/niflags.h:43
void NiTFlags_unsigned_short_NiProperty_SetBit(uint16_t* value, bool enable, uint16_t mask)
{
    if (enable)
        *value |= mask;
    else
        *value &= ~mask;
}

// @f4 0x1401d1db0  gamebryo/corelibs/nimain/NiAlphaProperty.h:41
namespace ns_NiAlphaProperty_SetBit {
struct NiAlphaProperty
{
    uint8_t unknown000[0x28];
    uint16_t m_uFlags;
    void SetBit(bool enable, uint16_t mask);
};

void NiAlphaProperty::SetBit(bool bVal, uint16_t uMask)
{
    if (bVal)
        m_uFlags |= uMask;
    else
        m_uFlags &= ~uMask;
}
}   // namespace ns_NiAlphaProperty_SetBit

// @f4 0x1401d1dd0  gamebryo/corelibs/nimain/NiAlphaProperty.inl:52
namespace ns_NiAlphaProperty_SetDestBlendMode {
struct NiAlphaProperty
{
    uint8_t unknown000[0x28];
    uint16_t m_uFlags;
    void SetDestBlendMode(uint16_t value);
};

void NiAlphaProperty::SetDestBlendMode(uint16_t eDestBlend)
{
    eDestBlend <<= 5;
    m_uFlags &= 0xfe1f;
    m_uFlags |= eDestBlend;
}
}   // namespace ns_NiAlphaProperty_SetDestBlendMode

// @f4 0x1401d1df0  bsshader/BSShaderProperty.h:429
namespace ns_BSShaderProperty_SetEffectShaderData {
struct SharedDataBlock
{
    long refCount;
};

void BSEffectShaderData_scalar_deleting_dtor(SharedDataBlock* block, int flags);

struct SharedDataUser
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    int limit;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    SharedDataBlock* block;
};

void BSShaderProperty_ClearRenderPasses(SharedDataUser* user);

// src: reasoned name (swaps the shared block reference, resets the limit, then refreshes)
void SharedDataUser_SetBlock(SharedDataUser* user, SharedDataBlock* apData)
{
    if (apData)
        _InterlockedIncrement(&apData->refCount);
    user->limit = 0x7fffffff;
    if (user->block && _InterlockedDecrement(&user->block->refCount) == 0 && user->block)
        BSEffectShaderData_scalar_deleting_dtor(user->block, 1);
    user->block = apData;
    BSShaderProperty_ClearRenderPasses(user);
}
}   // namespace ns_BSShaderProperty_SetEffectShaderData

// @f4 0x1401d1ec0  gamebryo/corelibs/nimain/NiAlphaProperty.inl:40
uint32_t NiAlphaProperty_SetSrcBlendMode(uint64_t self, uint64_t eSrcBlend)
{
    *reinterpret_cast<uint16_t*>(self + 0x28) = (*reinterpret_cast<const uint16_t*>(self + 0x28) & static_cast<uint16_t>(0xffe1));
    *reinterpret_cast<uint16_t*>(self + 0x28) = (*reinterpret_cast<const uint16_t*>(self + 0x28) | (static_cast<uint16_t>(eSrcBlend) + static_cast<uint16_t>(eSrcBlend)));
    return 0xffe1;
}

// @f4 0x1401d1ee0  gamebryo/corelibs/nimain/NiAlphaProperty.inl:78
struct NiAlphaProperty
{
    uint8_t unknown000[0x28];
    uint16_t m_uFlags;
    void SetTestMode(uint16_t bits);
};

void NiAlphaProperty::SetTestMode(uint16_t bits)
{
    m_uFlags = (m_uFlags & 0xe3ff) | (bits << 0xa);
}

// @f4 0x1401d1f00  gamebryo/corelibs/nimain/NiAlphaProperty.inl:134
namespace ns_NiAlphaProperty_Type {
class NiAlphaProperty;

int NiAlphaProperty_Type(const NiAlphaProperty*)
{
    return 0;
}
}   // namespace ns_NiAlphaProperty_Type

// @f4 0x1401d1f60  VC/xstring:2217
struct StringBuffer {
    uint8_t* data;
    uint8_t pad8[0x8];
    uint64_t size;
    uint64_t capacity;
};

void std_basic_string_char_std_char_traits_char_std_allocator_char_Eos(StringBuffer* s, uint64_t length)
{
    s->size = length;
    uint8_t* p = s->capacity >= 0x10 ? s->data : (uint8_t*)s;
    p[length] = 0;
}

// @f4 0x1401d1f80  VC/deque:906
namespace ns_std_Deque_alloc_Free_proxy_Value {
namespace std {
struct _Container_proxy;

// The msvcp110 export the game's code calls (the inline header version is empty without iterator debugging).
struct _Container_base12 {
    __declspec(dllimport) void _Orphan_all();

    _Container_proxy* _Myproxy;
};
}

extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock) throw();  // MemoryManager::Deallocate

// The iterator-debugging proxy holder of a std container whose allocator frees through the MemoryManager.
struct MemoryManagerContainerProxyBase : std::_Container_base12 {
    void _Free_proxy();
};

// src: VS2012 <xmemory>/<vector> (_Free_proxy: orphan every iterator, free the proxy, clear the pointer);
// the owning container type is not known.
void MemoryManagerContainerProxyBase::_Free_proxy()
{
    _Orphan_all();
    void* proxy = _Myproxy;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, proxy, false);
    _Myproxy = 0;
}
}   // namespace ns_std_Deque_alloc_Free_proxy_Value

// @f4 0x1401d1fe0  VC/deque:906
namespace ns_std_Deque_alloc_Free_proxy_Reader {
// src: PC_PDB_2019 0x1401d1fe0
// std::_Deque_alloc<0, std::_Deque_base_types<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> > >::_Free_proxy
// Original source file: Shared/Misc/GlobalFunc.cpp

namespace std
{
	// The container base; its orphan bookkeeping is an imported CRT routine.
	class _Container_base12
	{
	public:
		__declspec(dllimport) void _Orphan_all();
	};
}

// The game's build declares this static member with a name Visual C++ 2012 cannot emit
// (it mangles static members as S, the shared symbols bind K), so it is called by its
// placeholder, as the shared header convention allows.
extern "C" void MemoryManager_UpdateInitState(char* pManager, unsigned int* pInitState);

extern char         MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class _Deque_alloc : public std::_Container_base12
{
public:
	void** _Pmap;

	void _Free_proxy();
};

void _Deque_alloc::_Free_proxy()
{
	_Orphan_all();

	void* pMap = _Pmap;
	if (MemoryManager_Instance_uiinitFence != 2) {
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(pMap, false);
	_Pmap = 0;
}
}   // namespace ns_std_Deque_alloc_Free_proxy_Reader

// @f4 0x1401d20a0  VC/xstring:2253
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_Tidy {
struct String {
    uint8_t* data;
    uint8_t pad8[0x8];
    uint64_t size;
    uint64_t capacity;

    void std_basic_string_char_std_char_traits_char_std_allocator_char_Tidy(bool _Built, uint64_t _Newsize);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void memcpy_2(void*, void*, uint64_t);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void String::std_basic_string_char_std_char_traits_char_std_allocator_char_Tidy(bool _Built, uint64_t _Newsize)
{
    if (_Built && 0x10 <= capacity)
    {
        uint8_t* ptr = data;
        if (1 <= _Newsize)
            memcpy_2(this, ptr, _Newsize);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
    }
    capacity = 0xf;
    size = _Newsize;
    ((uint8_t*)_Newsize)[(uintptr_t)this] = 0;
}
}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_Tidy

// @f4 0x1401d2200  VC/deque:1857
namespace ns_std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_Tidy {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

static inline void Free_1401d2200(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

struct String_1401d2200
{
    union
    {
        char buf[16];
        char* ptr;
    };
    uint64_t size;
    uint64_t capacity;

    void Tidy()
    {
        if (capacity >= 16)
        {
            char* p = ptr;
            Free_1401d2200(p);
        }
        capacity = 15;
        size = 0;
        buf[0] = 0;
    }
};

struct ErrorInfo
{
    char pad00[0x18];
    String_1401d2200 message_;      // 0x18
};

struct EntryDeque_1401d2200
{
    void* proxy;                // 0x00
    ErrorInfo** map;      // 0x08
    uint64_t mapSize;           // 0x10
    uint64_t offset;            // 0x18
    uint64_t size;              // 0x20

    enum { BlockSize = 1 };

    bool empty() const { return size == 0; }
    uint64_t GetBlock(uint64_t off) const { return (off / BlockSize) & (mapSize - 1); }
    void pop_back()
    {
        if (!empty())
        {
            uint64_t newOffset = size + offset - 1;
            uint64_t block = GetBlock(newOffset);
            (map[block] + newOffset % BlockSize)->message_.Tidy();
            if (--size == 0)
                offset = 0;
        }
    }

    void std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_Tidy();
};

void EntryDeque_1401d2200::std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_Tidy()
{
    while (!empty())
        pop_back();
    for (uint64_t count = mapSize; count > 0;)
    {
        --count;
        if (map[count])
            Free_1401d2200(map[count]);
    }
    if (map)
        Free_1401d2200(map);
    mapSize = 0;
    map = 0;
}
}   // namespace ns_std_deque_Json_Reader_ErrorInfo_std_allocator_Json_Reader_ErrorInfo_Tidy

// @f4 0x1401d2360  VC/iosfwd:528
namespace ns_std_char_traits_char_copy {
uint64_t memcpy_2();

uint64_t std_char_traits_char_copy(uint64_t _First1, uint64_t _First2, uint64_t _Count)
{
    if (_Count == 0) {
        return _First1;
    }
    memcpy_2();
    return _First1;
}
}   // namespace ns_std_char_traits_char_copy

// @f4 0x1401d2380  VC/xmemory0:886
namespace ns_std_Wrap_alloc_std_allocator_char_deallocate_GlobalFunc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_std_allocator_char_deallocate_GlobalFunc(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_char_deallocate_GlobalFunc

// @f4 0x1401d23c0  VC/xmemory0:886
namespace ns_std_Wrap_alloc_std_allocator_Json_Value_deallocate_GlobalFunc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_std_allocator_Json_Value_deallocate_GlobalFunc(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_Value_deallocate_GlobalFunc

// @f4 0x1401d2400  VC/xmemory0:886
namespace ns_std_Wrap_alloc_std_allocator_Json_Reader_ErrorInfo_deallocate_GlobalFunc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_std_allocator_Json_Reader_ErrorInfo_deallocate_GlobalFunc(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_Reader_ErrorInfo_deallocate_GlobalFunc

// @f4 0x1401d2440  VC/xmemory0:886
namespace ns_std_Wrap_alloc_std_allocator_Json_Value_deallocate_GlobalFunc_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_std_allocator_Json_Value_deallocate_GlobalFunc_2(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_Value_deallocate_GlobalFunc_2

// @f4 0x1401d2480  VC/xmemory0:886
namespace ns_std_Wrap_alloc_std_allocator_std_Container_proxy_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_std_allocator_std_Container_proxy_deallocate(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_std_Container_proxy_deallocate

// @f4 0x1401d24c0  VC/xmemory0:886
namespace ns_std_Wrap_alloc_std_allocator_Json_Reader_ErrorInfo_deallocate_GlobalFunc_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_std_allocator_Json_Reader_ErrorInfo_deallocate_GlobalFunc_2(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_Wrap_alloc_std_allocator_Json_Reader_ErrorInfo_deallocate_GlobalFunc_2

// @f4 0x1401d2500  VC/xmemory0:585
namespace ns_std_allocator_char_deallocate_GlobalFunc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_char_deallocate_GlobalFunc(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_char_deallocate_GlobalFunc

// @f4 0x1401d2540  VC/xmemory0:585
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_Json_Value_deallocate_GlobalFunc(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1401d2580  VC/xmemory0:585
namespace ns_std_allocator_Json_Reader_ErrorInfo_deallocate_GlobalFunc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_Json_Reader_ErrorInfo_deallocate_GlobalFunc(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_Json_Reader_ErrorInfo_deallocate_GlobalFunc

// @f4 0x1401d25c0  VC/xmemory0:585
namespace ns_std_allocator_Json_Value_deallocate_GlobalFunc_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_Json_Value_deallocate_GlobalFunc_2(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_Json_Value_deallocate_GlobalFunc_2

// @f4 0x1401d2600  VC/xmemory0:585
namespace ns_std_allocator_std_Container_proxy_deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_std_Container_proxy_deallocate(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_std_Container_proxy_deallocate

// @f4 0x1401d2640  VC/xmemory0:585
namespace ns_std_allocator_Json_Reader_ErrorInfo_deallocate_GlobalFunc_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_Json_Reader_ErrorInfo_deallocate_GlobalFunc_2(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_Json_Reader_ErrorInfo_deallocate_GlobalFunc_2

// @f4 0x1429afa50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GlobalFunc {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GlobalFunc;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GlobalFunc(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GlobalFunc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GlobalFunc

// @f4 0x1429afa60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GlobalFunc {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GlobalFunc;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GlobalFunc(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GlobalFunc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GlobalFunc

// @f4 0x1429afa70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GlobalFunc {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GlobalFunc;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GlobalFunc(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GlobalFunc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GlobalFunc

// @f4 0x1429afa80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GlobalFunc {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GlobalFunc;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GlobalFunc(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GlobalFunc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GlobalFunc

// @f4 0x1429afa90  shared/misc/GlobalFunc.cpp:1725
namespace ns_init_FixedStrings_ActorMobilityNotFullyCrippled {
struct BSFixedString;
extern BSFixedString FixedStrings_ActorMobilityNotFullyCrippled;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_ActorMobilityNotFullyCrippled();
int atexit_atonexit(void (*function)());

// Builds the global "bActorMobilityNotFullyCrippled" string and schedules its release.  src: STRING "bActorMobilityNotFullyCrippled"
int init_FixedStrings_ActorMobilityNotFullyCrippled()
{
    BSFixedString_ctor_char(&FixedStrings_ActorMobilityNotFullyCrippled, "bActorMobilityNotFullyCrippled");
    return atexit_atonexit(atexit_FixedStrings_ActorMobilityNotFullyCrippled);
}
}   // namespace ns_init_FixedStrings_ActorMobilityNotFullyCrippled

// @f4 0x1429afac0  bsanimation/BSSubGraphDataTypes.h:71
extern char EmptyIdentifierSC_GlobalFunc;
void SubgraphIdentifier_ctor_uint64(void *object, int value);

void init_SubgraphDataUtils_EmptyIdentifierSC_GlobalFunc() { SubgraphIdentifier_ctor_uint64(&EmptyIdentifierSC_GlobalFunc, 0); }

// @f4 0x1429afad0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_GlobalFunc {
extern float fHk2BSScaleSC_GlobalFunc;
extern float fBS2HkScaleSC_GlobalFunc;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_GlobalFunc()
{
    fBS2HkScaleSC_GlobalFunc = 1.0f / fHk2BSScaleSC_GlobalFunc;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_GlobalFunc

// @f4 0x1429afaf0  shared/misc/GlobalFunc.cpp:1651
namespace ns_init_FixedStrings_strActorResponse {
struct BSFixedString;
extern BSFixedString FixedStrings_strActorResponse;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strActorResponse();
int atexit_atonexit(void (*function)());

// Builds the global "ActorResponse" string and schedules its release.  src: STRING "ActorResponse"
int init_FixedStrings_strActorResponse()
{
    BSFixedString_ctor_char(&FixedStrings_strActorResponse, "ActorResponse");
    return atexit_atonexit(atexit_FixedStrings_strActorResponse);
}
}   // namespace ns_init_FixedStrings_strActorResponse

// @f4 0x1429afb20  shared/misc/GlobalFunc.cpp:1724
namespace ns_init_FixedStrings_strAimCrippleWobble {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimCrippleWobble;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAimCrippleWobble();
int atexit_atonexit(void (*function)());

// Builds the global "fCrippledWobbleWeight" string and schedules its release.  src: STRING "fCrippledWobbleWeight"
int init_FixedStrings_strAimCrippleWobble()
{
    BSFixedString_ctor_char(&FixedStrings_strAimCrippleWobble, "fCrippledWobbleWeight");
    return atexit_atonexit(atexit_FixedStrings_strAimCrippleWobble);
}
}   // namespace ns_init_FixedStrings_strAimCrippleWobble

// @f4 0x1429afb50  shared/misc/GlobalFunc.cpp:1699
namespace ns_init_FixedStrings_strAimHeadingCurrent {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimHeadingCurrent;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAimHeadingCurrent();
int atexit_atonexit(void (*function)());

// Builds the global "AimHeadingCurrent" string and schedules its release.  src: STRING "AimHeadingCurrent"
int init_FixedStrings_strAimHeadingCurrent()
{
    BSFixedString_ctor_char(&FixedStrings_strAimHeadingCurrent, "AimHeadingCurrent");
    return atexit_atonexit(atexit_FixedStrings_strAimHeadingCurrent);
}
}   // namespace ns_init_FixedStrings_strAimHeadingCurrent

// @f4 0x1429afb80  shared/misc/GlobalFunc.cpp:1695
namespace ns_init_FixedStrings_strAimHeadingMaxLeft {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimHeadingMaxLeft;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAimHeadingMaxLeft();
int atexit_atonexit(void (*function)());

// Builds the global "AimHeadingMaxCCW" string and schedules its release.  src: STRING "AimHeadingMaxCCW"
int init_FixedStrings_strAimHeadingMaxLeft()
{
    BSFixedString_ctor_char(&FixedStrings_strAimHeadingMaxLeft, "AimHeadingMaxCCW");
    return atexit_atonexit(atexit_FixedStrings_strAimHeadingMaxLeft);
}
}   // namespace ns_init_FixedStrings_strAimHeadingMaxLeft

// @f4 0x1429afbb0  shared/misc/GlobalFunc.cpp:1696
namespace ns_init_FixedStrings_strAimHeadingMaxRight {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimHeadingMaxRight;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAimHeadingMaxRight();
int atexit_atonexit(void (*function)());

// Builds the global "AimHeadingMaxCW" string and schedules its release.  src: STRING "AimHeadingMaxCW"
int init_FixedStrings_strAimHeadingMaxRight()
{
    BSFixedString_ctor_char(&FixedStrings_strAimHeadingMaxRight, "AimHeadingMaxCW");
    return atexit_atonexit(atexit_FixedStrings_strAimHeadingMaxRight);
}
}   // namespace ns_init_FixedStrings_strAimHeadingMaxRight

// @f4 0x1429afbe0  shared/misc/GlobalFunc.cpp:1700
namespace ns_init_FixedStrings_strAimLookingCurrent {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimLookingCurrent;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAimLookingCurrent();
int atexit_atonexit(void (*function)());

// Builds the global "AimPitchCurrent" string and schedules its release.  src: STRING "AimPitchCurrent"
int init_FixedStrings_strAimLookingCurrent()
{
    BSFixedString_ctor_char(&FixedStrings_strAimLookingCurrent, "AimPitchCurrent");
    return atexit_atonexit(atexit_FixedStrings_strAimLookingCurrent);
}
}   // namespace ns_init_FixedStrings_strAimLookingCurrent

// @f4 0x1429afc10  shared/misc/GlobalFunc.cpp:1698
namespace ns_init_FixedStrings_strAimLookingMaxDown {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimLookingMaxDown;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAimLookingMaxDown();
int atexit_atonexit(void (*function)());

// Builds the global "AimPitchMaxDown" string and schedules its release.  src: STRING "AimPitchMaxDown"
int init_FixedStrings_strAimLookingMaxDown()
{
    BSFixedString_ctor_char(&FixedStrings_strAimLookingMaxDown, "AimPitchMaxDown");
    return atexit_atonexit(atexit_FixedStrings_strAimLookingMaxDown);
}
}   // namespace ns_init_FixedStrings_strAimLookingMaxDown

// @f4 0x1429afc40  shared/misc/GlobalFunc.cpp:1697
namespace ns_init_FixedStrings_strAimLookingMaxUp {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimLookingMaxUp;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAimLookingMaxUp();
int atexit_atonexit(void (*function)());

// Builds the global "AimPitchMaxUp" string and schedules its release.  src: STRING "AimPitchMaxUp"
int init_FixedStrings_strAimLookingMaxUp()
{
    BSFixedString_ctor_char(&FixedStrings_strAimLookingMaxUp, "AimPitchMaxUp");
    return atexit_atonexit(atexit_FixedStrings_strAimLookingMaxUp);
}
}   // namespace ns_init_FixedStrings_strAimLookingMaxUp

// @f4 0x1429afc70  shared/misc/GlobalFunc.cpp:1594
namespace ns_init_FixedStrings_strAimSightsName {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimSightsName;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAimSightsName();
int atexit_atonexit(void (*function)());

// Builds the global "AimSight" string and schedules its release.  src: STRING "AimSight"
int init_FixedStrings_strAimSightsName()
{
    BSFixedString_ctor_char(&FixedStrings_strAimSightsName, "AimSight");
    return atexit_atonexit(atexit_FixedStrings_strAimSightsName);
}
}   // namespace ns_init_FixedStrings_strAimSightsName

// @f4 0x1429afca0  shared/misc/GlobalFunc.cpp:1722
namespace ns_init_FixedStrings_strAimWobble {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimWobble;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAimWobble();
int atexit_atonexit(void (*function)());

// Builds the global "AimWobble" string and schedules its release.  src: STRING "AimWobble"
int init_FixedStrings_strAimWobble()
{
    BSFixedString_ctor_char(&FixedStrings_strAimWobble, "AimWobble");
    return atexit_atonexit(atexit_FixedStrings_strAimWobble);
}
}   // namespace ns_init_FixedStrings_strAimWobble

// @f4 0x1429afcd0  shared/misc/GlobalFunc.cpp:1723
namespace ns_init_FixedStrings_strAimWobbleSpeedMult {
struct BSFixedString;
extern BSFixedString FixedStrings_strAimWobbleSpeedMult;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAimWobbleSpeedMult();
int atexit_atonexit(void (*function)());

// Builds the global "AimWobbleSpeedMult" string and schedules its release.  src: STRING "AimWobbleSpeedMult"
int init_FixedStrings_strAimWobbleSpeedMult()
{
    BSFixedString_ctor_char(&FixedStrings_strAimWobbleSpeedMult, "AimWobbleSpeedMult");
    return atexit_atonexit(atexit_FixedStrings_strAimWobbleSpeedMult);
}
}   // namespace ns_init_FixedStrings_strAimWobbleSpeedMult

// @f4 0x1429afd00  shared/misc/GlobalFunc.cpp:1689
namespace ns_init_FixedStrings_strAllowRotation {
struct BSFixedString;
extern BSFixedString FixedStrings_strAllowRotation;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAllowRotation();
int atexit_atonexit(void (*function)());

// Builds the global "bAllowRotation" string and schedules its release.  src: STRING "bAllowRotation"
int init_FixedStrings_strAllowRotation()
{
    BSFixedString_ctor_char(&FixedStrings_strAllowRotation, "bAllowRotation");
    return atexit_atonexit(atexit_FixedStrings_strAllowRotation);
}
}   // namespace ns_init_FixedStrings_strAllowRotation

// @f4 0x1429afd30  shared/misc/GlobalFunc.cpp:1620
namespace ns_init_FixedStrings_strAmmoMultiple {
struct BSFixedString;
extern BSFixedString FixedStrings_strAmmoMultiple;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAmmoMultiple();
int atexit_atonexit(void (*function)());

// Builds the global "AmmoMultiple" string and schedules its release.  src: STRING "AmmoMultiple"
int init_FixedStrings_strAmmoMultiple()
{
    BSFixedString_ctor_char(&FixedStrings_strAmmoMultiple, "AmmoMultiple");
    return atexit_atonexit(atexit_FixedStrings_strAmmoMultiple);
}
}   // namespace ns_init_FixedStrings_strAmmoMultiple

// @f4 0x1429afd60  shared/misc/GlobalFunc.cpp:1619
namespace ns_init_FixedStrings_strAmmoSingle {
struct BSFixedString;
extern BSFixedString FixedStrings_strAmmoSingle;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAmmoSingle();
int atexit_atonexit(void (*function)());

// Builds the global "AmmoSingle" string and schedules its release.  src: STRING "AmmoSingle"
int init_FixedStrings_strAmmoSingle()
{
    BSFixedString_ctor_char(&FixedStrings_strAmmoSingle, "AmmoSingle");
    return atexit_atonexit(atexit_FixedStrings_strAmmoSingle);
}
}   // namespace ns_init_FixedStrings_strAmmoSingle

// @f4 0x1429afd90  shared/misc/GlobalFunc.cpp:1750
namespace ns_init_FixedStrings_strAnimObjDraw {
struct BSFixedString;
extern BSFixedString FixedStrings_strAnimObjDraw;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAnimObjDraw();
int atexit_atonexit(void (*function)());

// Builds the global "AnimObjDraw" string and schedules its release.  src: STRING "AnimObjDraw"
int init_FixedStrings_strAnimObjDraw()
{
    BSFixedString_ctor_char(&FixedStrings_strAnimObjDraw, "AnimObjDraw");
    return atexit_atonexit(atexit_FixedStrings_strAnimObjDraw);
}
}   // namespace ns_init_FixedStrings_strAnimObjDraw

// @f4 0x1429afdc0  shared/misc/GlobalFunc.cpp:1749
namespace ns_init_FixedStrings_strAnimObjLoad {
struct BSFixedString;
extern BSFixedString FixedStrings_strAnimObjLoad;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAnimObjLoad();
int atexit_atonexit(void (*function)());

// Builds the global "AnimObjLoad" string and schedules its release.  src: STRING "AnimObjLoad"
int init_FixedStrings_strAnimObjLoad()
{
    BSFixedString_ctor_char(&FixedStrings_strAnimObjLoad, "AnimObjLoad");
    return atexit_atonexit(atexit_FixedStrings_strAnimObjLoad);
}
}   // namespace ns_init_FixedStrings_strAnimObjLoad

// @f4 0x1429afdf0  shared/misc/GlobalFunc.cpp:1628
namespace ns_init_FixedStrings_strAnimVariableScaleName {
struct BSFixedString;
extern BSFixedString FixedStrings_strAnimVariableScaleName;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAnimVariableScaleName();
int atexit_atonexit(void (*function)());

// Builds the global "fScale" string and schedules its release.  src: STRING "fScale"
int init_FixedStrings_strAnimVariableScaleName()
{
    BSFixedString_ctor_char(&FixedStrings_strAnimVariableScaleName, "fScale");
    return atexit_atonexit(atexit_FixedStrings_strAnimVariableScaleName);
}
}   // namespace ns_init_FixedStrings_strAnimVariableScaleName

// @f4 0x1429afe20  shared/misc/GlobalFunc.cpp:1688
namespace ns_init_FixedStrings_strAnimationDriven {
struct BSFixedString;
extern BSFixedString FixedStrings_strAnimationDriven;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAnimationDriven();
int atexit_atonexit(void (*function)());

// Builds the global "bAnimationDriven" string and schedules its release.  src: STRING "bAnimationDriven"
int init_FixedStrings_strAnimationDriven()
{
    BSFixedString_ctor_char(&FixedStrings_strAnimationDriven, "bAnimationDriven");
    return atexit_atonexit(atexit_FixedStrings_strAnimationDriven);
}
}   // namespace ns_init_FixedStrings_strAnimationDriven

// @f4 0x1429afe50  shared/misc/GlobalFunc.cpp:1729
namespace ns_init_FixedStrings_strArmorModBodyPartPropName {
struct BSFixedString;
extern BSFixedString FixedStrings_strArmorModBodyPartPropName;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strArmorModBodyPartPropName();
int atexit_atonexit(void (*function)());

// Builds the global "ebBodyPart" string and schedules its release.  src: STRING "ebBodyPart"
int init_FixedStrings_strArmorModBodyPartPropName()
{
    BSFixedString_ctor_char(&FixedStrings_strArmorModBodyPartPropName, "ebBodyPart");
    return atexit_atonexit(atexit_FixedStrings_strArmorModBodyPartPropName);
}
}   // namespace ns_init_FixedStrings_strArmorModBodyPartPropName

// @f4 0x1429afe80  shared/misc/GlobalFunc.cpp:1597
namespace ns_init_FixedStrings_strArrow0 {
struct BSFixedString;
extern BSFixedString FixedStrings_strArrow0;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strArrow0();
int atexit_atonexit(void (*function)());

// Builds the global "Arrow:0" string and schedules its release.  src: STRING "Arrow:0"
int init_FixedStrings_strArrow0()
{
    BSFixedString_ctor_char(&FixedStrings_strArrow0, "Arrow:0");
    return atexit_atonexit(atexit_FixedStrings_strArrow0);
}
}   // namespace ns_init_FixedStrings_strArrow0

// @f4 0x1429afeb0  shared/misc/GlobalFunc.cpp:1586
namespace ns_init_FixedStrings_strArrow {
struct BSFixedString;
extern BSFixedString FixedStrings_strArrow;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strArrow();
int atexit_atonexit(void (*function)());

// Builds the global "Arrow" string and schedules its release.  src: STRING "Arrow"
int init_FixedStrings_strArrow()
{
    BSFixedString_ctor_char(&FixedStrings_strArrow, "Arrow");
    return atexit_atonexit(atexit_FixedStrings_strArrow);
}
}   // namespace ns_init_FixedStrings_strArrow

// @f4 0x1429afee0  shared/misc/GlobalFunc.cpp:1587
namespace ns_init_FixedStrings_strArrowQuiver {
struct BSFixedString;
extern BSFixedString FixedStrings_strArrowQuiver;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strArrowQuiver();
int atexit_atonexit(void (*function)());

// Builds the global "ArrowQuiver" string and schedules its release.  src: STRING "ArrowQuiver"
int init_FixedStrings_strArrowQuiver()
{
    BSFixedString_ctor_char(&FixedStrings_strArrowQuiver, "ArrowQuiver");
    return atexit_atonexit(atexit_FixedStrings_strArrowQuiver);
}
}   // namespace ns_init_FixedStrings_strArrowQuiver

// @f4 0x1429aff10  shared/misc/GlobalFunc.cpp:1658
namespace ns_init_FixedStrings_strArrowRelease {
struct BSFixedString;
extern BSFixedString FixedStrings_strArrowRelease;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strArrowRelease();
int atexit_atonexit(void (*function)());

// Builds the global "arrowRelease" string and schedules its release.  src: STRING "arrowRelease"
int init_FixedStrings_strArrowRelease()
{
    BSFixedString_ctor_char(&FixedStrings_strArrowRelease, "arrowRelease");
    return atexit_atonexit(atexit_FixedStrings_strArrowRelease);
}
}   // namespace ns_init_FixedStrings_strArrowRelease

// @f4 0x1429aff40  shared/misc/GlobalFunc.cpp:1590
namespace ns_init_FixedStrings_strAttachLight {
struct BSFixedString;
extern BSFixedString FixedStrings_strAttachLight;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAttachLight();
int atexit_atonexit(void (*function)());

// Builds the global "p-AttachLight" string and schedules its release.  src: STRING "p-AttachLight"
int init_FixedStrings_strAttachLight()
{
    BSFixedString_ctor_char(&FixedStrings_strAttachLight, "p-AttachLight");
    return atexit_atonexit(atexit_FixedStrings_strAttachLight);
}
}   // namespace ns_init_FixedStrings_strAttachLight

// @f4 0x1429aff70  shared/misc/GlobalFunc.cpp:1591
namespace ns_init_FixedStrings_strAttachLightOverride {
struct BSFixedString;
extern BSFixedString FixedStrings_strAttachLightOverride;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAttachLightOverride();
int atexit_atonexit(void (*function)());

// Builds the global "p-AttachLightOverride" string and schedules its release.  src: STRING "p-AttachLightOverride"
int init_FixedStrings_strAttachLightOverride()
{
    BSFixedString_ctor_char(&FixedStrings_strAttachLightOverride, "p-AttachLightOverride");
    return atexit_atonexit(atexit_FixedStrings_strAttachLightOverride);
}
}   // namespace ns_init_FixedStrings_strAttachLightOverride

// @f4 0x1429affa0  shared/misc/GlobalFunc.cpp:1565
namespace ns_init_FixedStrings_strAttachSound {
struct BSFixedString;
extern BSFixedString FixedStrings_strAttachSound;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAttachSound();
int atexit_atonexit(void (*function)());

// Builds the global "AttachSound" string and schedules its release.  src: STRING "AttachSound"
int init_FixedStrings_strAttachSound()
{
    BSFixedString_ctor_char(&FixedStrings_strAttachSound, "AttachSound");
    return atexit_atonexit(atexit_FixedStrings_strAttachSound);
}
}   // namespace ns_init_FixedStrings_strAttachSound

// @f4 0x1429affd0  shared/misc/GlobalFunc.cpp:1726
namespace ns_init_FixedStrings_strAttackStopEvent {
struct BSFixedString;
extern BSFixedString FixedStrings_strAttackStopEvent;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FixedStrings_strAttackStopEvent();
int atexit_atonexit(void (*function)());

// Builds the global "attackStop" string and schedules its release.  src: STRING "attackStop"
int init_FixedStrings_strAttackStopEvent()
{
    BSFixedString_ctor_char(&FixedStrings_strAttackStopEvent, "attackStop");
    return atexit_atonexit(atexit_FixedStrings_strAttackStopEvent);
}
}   // namespace ns_init_FixedStrings_strAttackStopEvent

// @f4 0x1429b0000  shared/misc/GlobalFunc.cpp:1673
namespace ns_init_FixedStrings_strAttackWinEnd {
class BSFixedString;

extern BSFixedString FixedStrings_strAttackWinEnd;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strAttackWinEnd();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strAttackWinEnd()
{
    BSFixedString_ctor_char(&FixedStrings_strAttackWinEnd, "AttackWinEnd");
    atexit_atonexit(atexit_FixedStrings_strAttackWinEnd);
}
}   // namespace ns_init_FixedStrings_strAttackWinEnd

// @f4 0x1429b0030  shared/misc/GlobalFunc.cpp:1672
namespace ns_init_FixedStrings_strAttackWinStart {
class BSFixedString;

extern BSFixedString FixedStrings_strAttackWinStart;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strAttackWinStart();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strAttackWinStart()
{
    BSFixedString_ctor_char(&FixedStrings_strAttackWinStart, "AttackWinStart");
    atexit_atonexit(atexit_FixedStrings_strAttackWinStart);
}
}   // namespace ns_init_FixedStrings_strAttackWinStart

// @f4 0x1429b0060  shared/misc/GlobalFunc.cpp:1579
namespace ns_init_FixedStrings_strAxeBone {
class BSFixedString;

extern BSFixedString FixedStrings_strAxeBone;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strAxeBone();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strAxeBone()
{
    BSFixedString_ctor_char(&FixedStrings_strAxeBone, "WeaponAxe");
    atexit_atonexit(atexit_FixedStrings_strAxeBone);
}
}   // namespace ns_init_FixedStrings_strAxeBone

// @f4 0x1429b0090  shared/misc/GlobalFunc.cpp:1600
namespace ns_init_FixedStrings_strBackpack {
class BSFixedString;

extern BSFixedString FixedStrings_strBackpack;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strBackpack();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strBackpack()
{
    BSFixedString_ctor_char(&FixedStrings_strBackpack, "Backpack");
    atexit_atonexit(atexit_FixedStrings_strBackpack);
}
}   // namespace ns_init_FixedStrings_strBackpack

// @f4 0x1429b00c0  shared/misc/GlobalFunc.cpp:1563
namespace ns_init_FixedStrings_strBip01Spine2 {
extern unsigned char FixedStrings_strBip01Spine2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_FixedStrings_strBip01Spine2();

void init_FixedStrings_strBip01Spine2()
{
    BSFixedString_ctor_char(FixedStrings_strBip01Spine2, "NPC Spine2 [Spn2]");
    atexit_atonexit(atexit_FixedStrings_strBip01Spine2);
}
}   // namespace ns_init_FixedStrings_strBip01Spine2

// @f4 0x1429b00f0  shared/misc/GlobalFunc.cpp:1562
namespace ns_init_FixedStrings_strBip01Spine {
// init_FixedStrings_strBip01Spine: static initialiser for the "NPC Spine [Spn0]" node name string; schedules its
// release at exit.

extern BSFixedString FixedStrings_strBip01Spine;

BSFixedString* BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
void atexit_FixedStrings_strBip01Spine();
int atexit_atonexit(void (*a_function)());

int init_FixedStrings_strBip01Spine()
{
    BSFixedString_ctor_char(&FixedStrings_strBip01Spine, "NPC Spine [Spn0]");
    return atexit_atonexit(atexit_FixedStrings_strBip01Spine);
}
}   // namespace ns_init_FixedStrings_strBip01Spine

// @f4 0x1429b0120  shared/misc/GlobalFunc.cpp:1602
namespace ns_init_FixedStrings_strBlastRadiusNode {
class BSFixedString;

extern BSFixedString FixedStrings_strBlastRadiusNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strBlastRadiusNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strBlastRadiusNode()
{
    BSFixedString_ctor_char(&FixedStrings_strBlastRadiusNode, "BlastRadiusNode");
    atexit_atonexit(atexit_FixedStrings_strBlastRadiusNode);
}
}   // namespace ns_init_FixedStrings_strBlastRadiusNode

// @f4 0x1429b0150  shared/misc/GlobalFunc.cpp:1621
namespace ns_init_FixedStrings_strBodyMorphOffset {
class BSFixedString;

extern BSFixedString FixedStrings_strBodyMorphOffset;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strBodyMorphOffset();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strBodyMorphOffset()
{
    BSFixedString_ctor_char(&FixedStrings_strBodyMorphOffset, "fBodyMorphOffset");
    atexit_atonexit(atexit_FixedStrings_strBodyMorphOffset);
}
}   // namespace ns_init_FixedStrings_strBodyMorphOffset

// @f4 0x1429b0180  shared/misc/GlobalFunc.cpp:1583
namespace ns_init_FixedStrings_strBowBone {
class BSFixedString;

extern BSFixedString FixedStrings_strBowBone;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strBowBone();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strBowBone()
{
    BSFixedString_ctor_char(&FixedStrings_strBowBone, "WeaponBow");
    atexit_atonexit(atexit_FixedStrings_strBowBone);
}
}   // namespace ns_init_FixedStrings_strBowBone

// @f4 0x1429b01b0  shared/misc/GlobalFunc.cpp:1643
namespace ns_init_FixedStrings_strBowZoom {
class BSFixedString;

extern BSFixedString FixedStrings_strBowZoom;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strBowZoom();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strBowZoom()
{
    BSFixedString_ctor_char(&FixedStrings_strBowZoom, "BowZoom");
    atexit_atonexit(atexit_FixedStrings_strBowZoom);
}
}   // namespace ns_init_FixedStrings_strBowZoom

// @f4 0x1429b01e0  shared/misc/GlobalFunc.cpp:1615
namespace ns_init_FixedStrings_strCameraControlNode {
class BSFixedString;

extern BSFixedString FixedStrings_strCameraControlNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strCameraControlNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strCameraControlNode()
{
    BSFixedString_ctor_char(&FixedStrings_strCameraControlNode, "Camera Control");
    atexit_atonexit(atexit_FixedStrings_strCameraControlNode);
}
}   // namespace ns_init_FixedStrings_strCameraControlNode

// @f4 0x1429b0210  shared/misc/GlobalFunc.cpp:1572
namespace ns_init_FixedStrings_strCloseString {
class BSFixedString;

extern BSFixedString FixedStrings_strCloseString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strCloseString();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strCloseString()
{
    BSFixedString_ctor_char(&FixedStrings_strCloseString, "Close");
    atexit_atonexit(atexit_FixedStrings_strCloseString);
}
}   // namespace ns_init_FixedStrings_strCloseString

// @f4 0x1429b0240  shared/misc/GlobalFunc.cpp:1702
namespace ns_init_FixedStrings_strConstraintOffset {
class BSFixedString;

extern BSFixedString FixedStrings_strConstraintOffset;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strConstraintOffset();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strConstraintOffset()
{
    BSFixedString_ctor_char(&FixedStrings_strConstraintOffset, "ConstraintOffset");
    atexit_atonexit(atexit_FixedStrings_strConstraintOffset);
}
}   // namespace ns_init_FixedStrings_strConstraintOffset

// @f4 0x1429b0270  shared/misc/GlobalFunc.cpp:1649
namespace ns_init_FixedStrings_strCrashLand {
class BSFixedString;

extern BSFixedString FixedStrings_strCrashLand;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strCrashLand();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strCrashLand()
{
    BSFixedString_ctor_char(&FixedStrings_strCrashLand, "bCrashLand");
    atexit_atonexit(atexit_FixedStrings_strCrashLand);
}
}   // namespace ns_init_FixedStrings_strCrashLand

// @f4 0x1429b02a0  shared/misc/GlobalFunc.cpp:1740
namespace ns_init_FixedStrings_strCullBoneEvent {
class BSFixedString;

extern BSFixedString FixedStrings_strCullBoneEvent;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strCullBoneEvent();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strCullBoneEvent()
{
    BSFixedString_ctor_char(&FixedStrings_strCullBoneEvent, "CullBone");
    atexit_atonexit(atexit_FixedStrings_strCullBoneEvent);
}
}   // namespace ns_init_FixedStrings_strCullBoneEvent

// @f4 0x1429b02d0  shared/misc/GlobalFunc.cpp:1573
namespace ns_init_FixedStrings_strDVPG {
class BSFixedString;

extern BSFixedString FixedStrings_strDVPG;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strDVPG();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strDVPG()
{
    BSFixedString_ctor_char(&FixedStrings_strDVPG, "DVPG");
    atexit_atonexit(atexit_FixedStrings_strDVPG);
}
}   // namespace ns_init_FixedStrings_strDVPG

// @f4 0x1429b0300  shared/misc/GlobalFunc.cpp:1578
namespace ns_init_FixedStrings_strDaggerBone {
class BSFixedString;

extern BSFixedString FixedStrings_strDaggerBone;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strDaggerBone();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strDaggerBone()
{
    BSFixedString_ctor_char(&FixedStrings_strDaggerBone, "WeaponDagger");
    atexit_atonexit(atexit_FixedStrings_strDaggerBone);
}
}   // namespace ns_init_FixedStrings_strDaggerBone

// @f4 0x1429b0330  shared/misc/GlobalFunc.cpp:1595
namespace ns_init_FixedStrings_strDecal {
class BSFixedString;

extern BSFixedString FixedStrings_strDecal;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strDecal();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strDecal()
{
    BSFixedString_ctor_char(&FixedStrings_strDecal, "Decal");
    atexit_atonexit(atexit_FixedStrings_strDecal);
}
}   // namespace ns_init_FixedStrings_strDecal

// @f4 0x1429b0360  shared/misc/GlobalFunc.cpp:1568
namespace ns_init_FixedStrings_strDecalNode {
class BSFixedString;

extern BSFixedString FixedStrings_strDecalNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strDecalNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strDecalNode()
{
    BSFixedString_ctor_char(&FixedStrings_strDecalNode, "Decal Node");
    atexit_atonexit(atexit_FixedStrings_strDecalNode);
}
}   // namespace ns_init_FixedStrings_strDecalNode

// @f4 0x1429b0390  shared/misc/GlobalFunc.cpp:1746
namespace ns_init_FixedStrings_strDialogueCameraEventRefNode {
class BSFixedString;

extern BSFixedString FixedStrings_strDialogueCameraEventRefNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strDialogueCameraEventRefNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strDialogueCameraEventRefNode()
{
    BSFixedString_ctor_char(&FixedStrings_strDialogueCameraEventRefNode, "DialogueCameraEventRefNode");
    atexit_atonexit(atexit_FixedStrings_strDialogueCameraEventRefNode);
}
}   // namespace ns_init_FixedStrings_strDialogueCameraEventRefNode

// @f4 0x1429b03c0  shared/misc/GlobalFunc.cpp:1745
namespace ns_init_FixedStrings_strDialogueCameraMidGroundNode {
class BSFixedString;

extern BSFixedString FixedStrings_strDialogueCameraMidGroundNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strDialogueCameraMidGroundNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strDialogueCameraMidGroundNode()
{
    BSFixedString_ctor_char(&FixedStrings_strDialogueCameraMidGroundNode, "DialogueCameraMidGroundNode");
    atexit_atonexit(atexit_FixedStrings_strDialogueCameraMidGroundNode);
}
}   // namespace ns_init_FixedStrings_strDialogueCameraMidGroundNode

// @f4 0x1429b03f0  shared/misc/GlobalFunc.cpp:1744
namespace ns_init_FixedStrings_strDialogueCameraMidLookAtNode {
class BSFixedString;

extern BSFixedString FixedStrings_strDialogueCameraMidLookAtNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strDialogueCameraMidLookAtNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strDialogueCameraMidLookAtNode()
{
    BSFixedString_ctor_char(&FixedStrings_strDialogueCameraMidLookAtNode, "DialogueCameraMidLookAtNode");
    atexit_atonexit(atexit_FixedStrings_strDialogueCameraMidLookAtNode);
}
}   // namespace ns_init_FixedStrings_strDialogueCameraMidLookAtNode

// @f4 0x1429b0420  shared/misc/GlobalFunc.cpp:1680
namespace ns_init_FixedStrings_strDirection {
class BSFixedString;

extern BSFixedString FixedStrings_strDirection;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strDirection();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strDirection()
{
    BSFixedString_ctor_char(&FixedStrings_strDirection, "Direction");
    atexit_atonexit(atexit_FixedStrings_strDirection);
}
}   // namespace ns_init_FixedStrings_strDirection

// @f4 0x1429b0450  shared/misc/GlobalFunc.cpp:1727
namespace ns_init_FixedStrings_strDirectionDegrees {
class BSFixedString;

extern BSFixedString FixedStrings_strDirectionDegrees;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strDirectionDegrees();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strDirectionDegrees()
{
    BSFixedString_ctor_char(&FixedStrings_strDirectionDegrees, "DirectionDegrees");
    atexit_atonexit(atexit_FixedStrings_strDirectionDegrees);
}
}   // namespace ns_init_FixedStrings_strDirectionDegrees

// @f4 0x1429b0480  shared/misc/GlobalFunc.cpp:1734
namespace ns_init_FixedStrings_strDismemberedLimbName {
class BSFixedString;

extern BSFixedString FixedStrings_strDismemberedLimbName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strDismemberedLimbName();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strDismemberedLimbName()
{
    BSFixedString_ctor_char(&FixedStrings_strDismemberedLimbName, "DismemberedLimb");
    atexit_atonexit(atexit_FixedStrings_strDismemberedLimbName);
}
}   // namespace ns_init_FixedStrings_strDismemberedLimbName

// @f4 0x1429b04b0  shared/misc/GlobalFunc.cpp:1765
class BSFixedString;

extern BSFixedString FixedStrings_strDogNose;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strDogNose();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strDogNose()
{
    BSFixedString_ctor_char(&FixedStrings_strDogNose, "Dogmeat_Nose");
    atexit_atonexit(atexit_FixedStrings_strDogNose);
}

// @f4 0x1429b04e0  shared/misc/GlobalFunc.cpp:1585
namespace ns_init_FixedStrings_strEditorMarker {
class BSFixedString;

extern BSFixedString FixedStrings_strEditorMarker;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strEditorMarker();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strEditorMarker()
{
    BSFixedString_ctor_char(&FixedStrings_strEditorMarker, "EditorMarker");
    atexit_atonexit(atexit_FixedStrings_strEditorMarker);
}
}   // namespace ns_init_FixedStrings_strEditorMarker

// @f4 0x1429b0510  shared/misc/GlobalFunc.cpp:1659
namespace ns_init_FixedStrings_strEndAnim {
class BSFixedString;

extern BSFixedString FixedStrings_strEndAnim;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strEndAnim();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strEndAnim()
{
    BSFixedString_ctor_char(&FixedStrings_strEndAnim, "EndAnim");
    atexit_atonexit(atexit_FixedStrings_strEndAnim);
}
}   // namespace ns_init_FixedStrings_strEndAnim

// @f4 0x1429b0540  shared/misc/GlobalFunc.cpp:1654
namespace ns_init_FixedStrings_strEnglish {
extern unsigned char FixedStrings_strEnglish[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_FixedStrings_strEnglish();

void init_FixedStrings_strEnglish()
{
    BSFixedString_ctor_char(FixedStrings_strEnglish, "en");
    atexit_atonexit(atexit_FixedStrings_strEnglish);
}
}   // namespace ns_init_FixedStrings_strEnglish

// @f4 0x1429b0570  shared/misc/GlobalFunc.cpp:1629
namespace ns_init_FixedStrings_strFemaleOffset {
class BSFixedString;

extern BSFixedString FixedStrings_strFemaleOffset;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strFemaleOffset();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strFemaleOffset()
{
    BSFixedString_ctor_char(&FixedStrings_strFemaleOffset, "FemaleOffset");
    atexit_atonexit(atexit_FixedStrings_strFemaleOffset);
}
}   // namespace ns_init_FixedStrings_strFemaleOffset

// @f4 0x1429b05a0  shared/misc/GlobalFunc.cpp:1692
namespace ns_init_FixedStrings_strFlameProjectileLength {
class BSFixedString;

extern BSFixedString FixedStrings_strFlameProjectileLength;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strFlameProjectileLength();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strFlameProjectileLength()
{
    BSFixedString_ctor_char(&FixedStrings_strFlameProjectileLength, "fFlameProjectileLength");
    atexit_atonexit(atexit_FixedStrings_strFlameProjectileLength);
}
}   // namespace ns_init_FixedStrings_strFlameProjectileLength

// @f4 0x1429b05d0  shared/misc/GlobalFunc.cpp:1758
namespace ns_init_FixedStrings_strForwardCastPointString {
class BSFixedString;

extern BSFixedString FixedStrings_strForwardCastPointString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strForwardCastPointString();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strForwardCastPointString()
{
    BSFixedString_ctor_char(&FixedStrings_strForwardCastPointString, "P-WS-AutoPlace");
    atexit_atonexit(atexit_FixedStrings_strForwardCastPointString);
}
}   // namespace ns_init_FixedStrings_strForwardCastPointString

// @f4 0x1429b0600  shared/misc/GlobalFunc.cpp:1690
namespace ns_init_FixedStrings_strGetUpType {
class BSFixedString;

extern BSFixedString FixedStrings_strGetUpType;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strGetUpType();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strGetUpType()
{
    BSFixedString_ctor_char(&FixedStrings_strGetUpType, "iGetUpType");
    atexit_atonexit(atexit_FixedStrings_strGetUpType);
}
}   // namespace ns_init_FixedStrings_strGetUpType

// @f4 0x1429b0630  shared/misc/GlobalFunc.cpp:1623
namespace ns_init_FixedStrings_strGraphDeleting {
class BSFixedString;

extern BSFixedString FixedStrings_strGraphDeleting;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strGraphDeleting();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strGraphDeleting()
{
    BSFixedString_ctor_char(&FixedStrings_strGraphDeleting, "GraphDeleting");
    atexit_atonexit(atexit_FixedStrings_strGraphDeleting);
}
}   // namespace ns_init_FixedStrings_strGraphDeleting

// @f4 0x1429b0660  shared/misc/GlobalFunc.cpp:1701
namespace ns_init_FixedStrings_strHavokDynamicEvent {
class BSFixedString;

extern BSFixedString FixedStrings_strHavokDynamicEvent;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strHavokDynamicEvent();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strHavokDynamicEvent()
{
    BSFixedString_ctor_char(&FixedStrings_strHavokDynamicEvent, "TurnDynamic");
    atexit_atonexit(atexit_FixedStrings_strHavokDynamicEvent);
}
}   // namespace ns_init_FixedStrings_strHavokDynamicEvent

// @f4 0x1429b0690  shared/misc/GlobalFunc.cpp:1609
namespace ns_init_FixedStrings_strHeadMagicNode {
class BSFixedString;

extern BSFixedString FixedStrings_strHeadMagicNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strHeadMagicNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strHeadMagicNode()
{
    BSFixedString_ctor_char(&FixedStrings_strHeadMagicNode, "Head");
    atexit_atonexit(atexit_FixedStrings_strHeadMagicNode);
}
}   // namespace ns_init_FixedStrings_strHeadMagicNode

// @f4 0x1429b06c0  shared/misc/GlobalFunc.cpp:1638
namespace ns_init_FixedStrings_strHitFrame {
class BSFixedString;

extern BSFixedString FixedStrings_strHitFrame;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strHitFrame();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strHitFrame()
{
    BSFixedString_ctor_char(&FixedStrings_strHitFrame, "HitFrame");
    atexit_atonexit(atexit_FixedStrings_strHitFrame);
}
}   // namespace ns_init_FixedStrings_strHitFrame

// @f4 0x1429b06f0  shared/misc/GlobalFunc.cpp:1713
namespace ns_init_FixedStrings_strHitReactionBodyPart {
class BSFixedString;

extern BSFixedString FixedStrings_strHitReactionBodyPart;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strHitReactionBodyPart();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strHitReactionBodyPart()
{
    BSFixedString_ctor_char(&FixedStrings_strHitReactionBodyPart, "cHitReactionBodyPart");
    atexit_atonexit(atexit_FixedStrings_strHitReactionBodyPart);
}
}   // namespace ns_init_FixedStrings_strHitReactionBodyPart

// @f4 0x1429b0720  shared/misc/GlobalFunc.cpp:1714
namespace ns_init_FixedStrings_strHitReactionDir {
class BSFixedString;

extern BSFixedString FixedStrings_strHitReactionDir;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strHitReactionDir();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strHitReactionDir()
{
    BSFixedString_ctor_char(&FixedStrings_strHitReactionDir, "cHitReactionDir");
    atexit_atonexit(atexit_FixedStrings_strHitReactionDir);
}
}   // namespace ns_init_FixedStrings_strHitReactionDir

// @f4 0x1429b0750  shared/misc/GlobalFunc.cpp:1709
namespace ns_init_FixedStrings_strHitReactionXChainTwist {
class BSFixedString;

extern BSFixedString FixedStrings_strHitReactionXChainTwist;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strHitReactionXChainTwist();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strHitReactionXChainTwist()
{
    BSFixedString_ctor_char(&FixedStrings_strHitReactionXChainTwist, "XTwist");
    atexit_atonexit(atexit_FixedStrings_strHitReactionXChainTwist);
}
}   // namespace ns_init_FixedStrings_strHitReactionXChainTwist

// @f4 0x1429b0780  shared/misc/GlobalFunc.cpp:1710
namespace ns_init_FixedStrings_strHitReactionYChainTwist {
class BSFixedString;

extern BSFixedString FixedStrings_strHitReactionYChainTwist;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strHitReactionYChainTwist();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strHitReactionYChainTwist()
{
    BSFixedString_ctor_char(&FixedStrings_strHitReactionYChainTwist, "YTwist");
    atexit_atonexit(atexit_FixedStrings_strHitReactionYChainTwist);
}
}   // namespace ns_init_FixedStrings_strHitReactionYChainTwist

// @f4 0x1429b07b0  shared/misc/GlobalFunc.cpp:1711
namespace ns_init_FixedStrings_strHitReactionZChainTwist {
class BSFixedString;

extern BSFixedString FixedStrings_strHitReactionZChainTwist;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strHitReactionZChainTwist();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strHitReactionZChainTwist()
{
    BSFixedString_ctor_char(&FixedStrings_strHitReactionZChainTwist, "ZTwist");
    atexit_atonexit(atexit_FixedStrings_strHitReactionZChainTwist);
}
}   // namespace ns_init_FixedStrings_strHitReactionZChainTwist

// @f4 0x1429b07e0  shared/misc/GlobalFunc.cpp:1616
namespace ns_init_FixedStrings_strHorseSaddleNode {
class BSFixedString;

extern BSFixedString FixedStrings_strHorseSaddleNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strHorseSaddleNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strHorseSaddleNode()
{
    BSFixedString_ctor_char(&FixedStrings_strHorseSaddleNode, "SaddleBone");
    atexit_atonexit(atexit_FixedStrings_strHorseSaddleNode);
}
}   // namespace ns_init_FixedStrings_strHorseSaddleNode

// @f4 0x1429b0810  shared/misc/GlobalFunc.cpp:1683
namespace ns_init_FixedStrings_strHorseSpeedSampled {
class BSFixedString;

extern BSFixedString FixedStrings_strHorseSpeedSampled;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strHorseSpeedSampled();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strHorseSpeedSampled()
{
    BSFixedString_ctor_char(&FixedStrings_strHorseSpeedSampled, "HorseSpeedSampled");
    atexit_atonexit(atexit_FixedStrings_strHorseSpeedSampled);
}
}   // namespace ns_init_FixedStrings_strHorseSpeedSampled

// @f4 0x1429b0840  shared/misc/GlobalFunc.cpp:1631
namespace ns_init_FixedStrings_strHumanoidFootIKEnable {
class BSFixedString;

extern BSFixedString FixedStrings_strHumanoidFootIKEnable;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strHumanoidFootIKEnable();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strHumanoidFootIKEnable()
{
    BSFixedString_ctor_char(&FixedStrings_strHumanoidFootIKEnable, "bHumanoidFootIKEnable");
    atexit_atonexit(atexit_FixedStrings_strHumanoidFootIKEnable);
}
}   // namespace ns_init_FixedStrings_strHumanoidFootIKEnable

// @f4 0x1429b0870  shared/misc/GlobalFunc.cpp:1719
namespace ns_init_FixedStrings_strIdleStopEvent {
class BSFixedString;

extern BSFixedString FixedStrings_strIdleStopEvent;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIdleStopEvent();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIdleStopEvent()
{
    BSFixedString_ctor_char(&FixedStrings_strIdleStopEvent, "IdleStop");
    atexit_atonexit(atexit_FixedStrings_strIdleStopEvent);
}
}   // namespace ns_init_FixedStrings_strIdleStopEvent

// @f4 0x1429b08a0  shared/misc/GlobalFunc.cpp:1748
namespace ns_init_FixedStrings_strIdleStopTime {
class BSFixedString;

extern BSFixedString FixedStrings_strIdleStopTime;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIdleStopTime();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIdleStopTime()
{
    BSFixedString_ctor_char(&FixedStrings_strIdleStopTime, "fIdleStopTime");
    atexit_atonexit(atexit_FixedStrings_strIdleStopTime);
}
}   // namespace ns_init_FixedStrings_strIdleStopTime

// @f4 0x1429b08d0  shared/misc/GlobalFunc.cpp:1667
namespace ns_init_FixedStrings_strImod {
class BSFixedString;

extern BSFixedString FixedStrings_strImod;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strImod();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strImod()
{
    BSFixedString_ctor_char(&FixedStrings_strImod, "Imod");
    atexit_atonexit(atexit_FixedStrings_strImod);
}
}   // namespace ns_init_FixedStrings_strImod

// @f4 0x1429b0900  shared/misc/GlobalFunc.cpp:1712
namespace ns_init_FixedStrings_strInitialStumbleDirection {
// FixedStrings::`dynamic initializer for 'strInitialStumbleDirection''
// src: PDB 1.10.155

extern const char str_fStumbleDir[];     // "fStumbleDir"
extern unsigned char FixedStrings_strInitialStumbleDirection[];  // FixedStrings::strInitialStumbleDirection

void BSFixedString_ctor_char(void* fixedString, const char* text);  // BSFixedString::BSFixedString
void atexit_FixedStrings_strInitialStumbleDirection();                                     // dynamic atexit destructor
int atexit_atonexit(void (*func)());                        // atexit

void init_FixedStrings_strInitialStumbleDirection()
{
    BSFixedString_ctor_char(FixedStrings_strInitialStumbleDirection, str_fStumbleDir);
    atexit_atonexit(atexit_FixedStrings_strInitialStumbleDirection);
}
}   // namespace ns_init_FixedStrings_strInitialStumbleDirection

// @f4 0x1429b0930  shared/misc/GlobalFunc.cpp:1647
namespace ns_init_FixedStrings_strInjured {
class BSFixedString;

extern BSFixedString FixedStrings_strInjured;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strInjured();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strInjured()
{
    BSFixedString_ctor_char(&FixedStrings_strInjured, "Injured");
    atexit_atonexit(atexit_FixedStrings_strInjured);
}
}   // namespace ns_init_FixedStrings_strInjured

// @f4 0x1429b0960  shared/misc/GlobalFunc.cpp:1694
namespace ns_init_FixedStrings_strIsAimActive {
class BSFixedString;

extern BSFixedString FixedStrings_strIsAimActive;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIsAimActive();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIsAimActive()
{
    BSFixedString_ctor_char(&FixedStrings_strIsAimActive, "bAimActive");
    atexit_atonexit(atexit_FixedStrings_strIsAimActive);
}
}   // namespace ns_init_FixedStrings_strIsAimActive

// @f4 0x1429b0990  shared/misc/GlobalFunc.cpp:1644
namespace ns_init_FixedStrings_strIsBowZoomed {
class BSFixedString;

extern BSFixedString FixedStrings_strIsBowZoomed;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIsBowZoomed();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIsBowZoomed()
{
    BSFixedString_ctor_char(&FixedStrings_strIsBowZoomed, "bBowZoomed");
    atexit_atonexit(atexit_FixedStrings_strIsBowZoomed);
}
}   // namespace ns_init_FixedStrings_strIsBowZoomed

// @f4 0x1429b09c0  shared/misc/GlobalFunc.cpp:1635
namespace ns_init_FixedStrings_strIsFemale {
class BSFixedString;

extern BSFixedString FixedStrings_strIsFemale;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIsFemale();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIsFemale()
{
    BSFixedString_ctor_char(&FixedStrings_strIsFemale, "bIsFemale");
    atexit_atonexit(atexit_FixedStrings_strIsFemale);
}
}   // namespace ns_init_FixedStrings_strIsFemale

// @f4 0x1429b09f0  shared/misc/GlobalFunc.cpp:1630
namespace ns_init_FixedStrings_strIsFirstPerson {
class BSFixedString;

extern BSFixedString FixedStrings_strIsFirstPerson;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIsFirstPerson();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIsFirstPerson()
{
    BSFixedString_ctor_char(&FixedStrings_strIsFirstPerson, "IsFirstPerson");
    atexit_atonexit(atexit_FixedStrings_strIsFirstPerson);
}
}   // namespace ns_init_FixedStrings_strIsFirstPerson

// @f4 0x1429b0a20  shared/misc/GlobalFunc.cpp:1732
namespace ns_init_FixedStrings_strIsGraphDriven {
class BSFixedString;

extern BSFixedString FixedStrings_strIsGraphDriven;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIsGraphDriven();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIsGraphDriven()
{
    BSFixedString_ctor_char(&FixedStrings_strIsGraphDriven, "bGraphDriven");
    atexit_atonexit(atexit_FixedStrings_strIsGraphDriven);
}
}   // namespace ns_init_FixedStrings_strIsGraphDriven

// @f4 0x1429b0a50  shared/misc/GlobalFunc.cpp:1742
namespace ns_init_FixedStrings_strIsInMT {
class BSFixedString;

extern BSFixedString FixedStrings_strIsInMT;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIsInMT();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIsInMT()
{
    BSFixedString_ctor_char(&FixedStrings_strIsInMT, "bIsInMT");
    atexit_atonexit(atexit_FixedStrings_strIsInMT);
}
}   // namespace ns_init_FixedStrings_strIsInMT

// @f4 0x1429b0a80  shared/misc/GlobalFunc.cpp:1741
namespace ns_init_FixedStrings_strIsInSneak {
class BSFixedString;

extern BSFixedString FixedStrings_strIsInSneak;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIsInSneak();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIsInSneak()
{
    BSFixedString_ctor_char(&FixedStrings_strIsInSneak, "iIsInSneak");
    atexit_atonexit(atexit_FixedStrings_strIsInSneak);
}
}   // namespace ns_init_FixedStrings_strIsInSneak

// @f4 0x1429b0ab0  shared/misc/GlobalFunc.cpp:1636
namespace ns_init_FixedStrings_strIsLeftCastReady {
class BSFixedString;

extern BSFixedString FixedStrings_strIsLeftCastReady;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIsLeftCastReady();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIsLeftCastReady()
{
    BSFixedString_ctor_char(&FixedStrings_strIsLeftCastReady, "bMLh_Ready");
    atexit_atonexit(atexit_FixedStrings_strIsLeftCastReady);
}
}   // namespace ns_init_FixedStrings_strIsLeftCastReady

// @f4 0x1429b0ae0  shared/misc/GlobalFunc.cpp:1626
namespace ns_init_FixedStrings_strIsNPC {
class BSFixedString;

extern BSFixedString FixedStrings_strIsNPC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIsNPC();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIsNPC()
{
    BSFixedString_ctor_char(&FixedStrings_strIsNPC, "IsNPC");
    atexit_atonexit(atexit_FixedStrings_strIsNPC);
}
}   // namespace ns_init_FixedStrings_strIsNPC

// @f4 0x1429b0b10  shared/misc/GlobalFunc.cpp:1625
namespace ns_init_FixedStrings_strIsPlayer {
class BSFixedString;

extern BSFixedString FixedStrings_strIsPlayer;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIsPlayer();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIsPlayer()
{
    BSFixedString_ctor_char(&FixedStrings_strIsPlayer, "IsPlayer");
    atexit_atonexit(atexit_FixedStrings_strIsPlayer);
}
}   // namespace ns_init_FixedStrings_strIsPlayer

// @f4 0x1429b0b40  shared/misc/GlobalFunc.cpp:1637
namespace ns_init_FixedStrings_strIsRightCastReady {
class BSFixedString;

extern BSFixedString FixedStrings_strIsRightCastReady;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIsRightCastReady();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIsRightCastReady()
{
    BSFixedString_ctor_char(&FixedStrings_strIsRightCastReady, "bMRh_Ready");
    atexit_atonexit(atexit_FixedStrings_strIsRightCastReady);
}
}   // namespace ns_init_FixedStrings_strIsRightCastReady

// @f4 0x1429b0b70  shared/misc/GlobalFunc.cpp:1624
namespace ns_init_FixedStrings_strIsShouting {
class BSFixedString;

extern BSFixedString FixedStrings_strIsShouting;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIsShouting();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIsShouting()
{
    BSFixedString_ctor_char(&FixedStrings_strIsShouting, "IsShouting");
    atexit_atonexit(atexit_FixedStrings_strIsShouting);
}
}   // namespace ns_init_FixedStrings_strIsShouting

// @f4 0x1429b0ba0  shared/misc/GlobalFunc.cpp:1634
namespace ns_init_FixedStrings_strIsVoiceReady {
class BSFixedString;

extern BSFixedString FixedStrings_strIsVoiceReady;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strIsVoiceReady();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strIsVoiceReady()
{
    BSFixedString_ctor_char(&FixedStrings_strIsVoiceReady, "bVoiceReady");
    atexit_atonexit(atexit_FixedStrings_strIsVoiceReady);
}
}   // namespace ns_init_FixedStrings_strIsVoiceReady

// @f4 0x1429b0bd0  shared/misc/GlobalFunc.cpp:1648
namespace ns_init_FixedStrings_strLand {
class BSFixedString;

extern BSFixedString FixedStrings_strLand;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLand();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLand()
{
    BSFixedString_ctor_char(&FixedStrings_strLand, "Land");
    atexit_atonexit(atexit_FixedStrings_strLand);
}
}   // namespace ns_init_FixedStrings_strLand

// @f4 0x1429b0c00  shared/misc/GlobalFunc.cpp:1650
namespace ns_init_FixedStrings_strLandTypeIndex {
class BSFixedString;

extern BSFixedString FixedStrings_strLandTypeIndex;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLandTypeIndex();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLandTypeIndex()
{
    BSFixedString_ctor_char(&FixedStrings_strLandTypeIndex, "LandTypeIndex");
    atexit_atonexit(atexit_FixedStrings_strLandTypeIndex);
}
}   // namespace ns_init_FixedStrings_strLandTypeIndex

// @f4 0x1429b0c30  shared/misc/GlobalFunc.cpp:1593
namespace ns_init_FixedStrings_strLaserSightsName {
class BSFixedString;

extern BSFixedString FixedStrings_strLaserSightsName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLaserSightsName();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLaserSightsName()
{
    BSFixedString_ctor_char(&FixedStrings_strLaserSightsName, "LaserSight");
    atexit_atonexit(atexit_FixedStrings_strLaserSightsName);
}
}   // namespace ns_init_FixedStrings_strLaserSightsName

// @f4 0x1429b0c60  shared/misc/GlobalFunc.cpp:1703
namespace ns_init_FixedStrings_strLeft {
class BSFixedString;

extern BSFixedString FixedStrings_strLeft;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLeft();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLeft()
{
    BSFixedString_ctor_char(&FixedStrings_strLeft, "Left");
    atexit_atonexit(atexit_FixedStrings_strLeft);
}
}   // namespace ns_init_FixedStrings_strLeft

// @f4 0x1429b0c90  shared/misc/GlobalFunc.cpp:1645
namespace ns_init_FixedStrings_strLeftGraphName {
class BSFixedString;

extern BSFixedString FixedStrings_strLeftGraphName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLeftGraphName();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLeftGraphName()
{
    BSFixedString_ctor_char(&FixedStrings_strLeftGraphName, "bLeftHand");
    atexit_atonexit(atexit_FixedStrings_strLeftGraphName);
}
}   // namespace ns_init_FixedStrings_strLeftGraphName

// @f4 0x1429b0cc0  shared/misc/GlobalFunc.cpp:1610
namespace ns_init_FixedStrings_strLeftMagicNode {
extern unsigned char FixedStrings_strLeftMagicNode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_FixedStrings_strLeftMagicNode();

void init_FixedStrings_strLeftMagicNode()
{
    BSFixedString_ctor_char(FixedStrings_strLeftMagicNode, "NPC L MagicNode [LMag]");
    atexit_atonexit(atexit_FixedStrings_strLeftMagicNode);
}
}   // namespace ns_init_FixedStrings_strLeftMagicNode

// @f4 0x1429b0cf0  shared/misc/GlobalFunc.cpp:1655
namespace ns_init_FixedStrings_strLeftSpellRelease {
class BSFixedString;

extern BSFixedString FixedStrings_strLeftSpellRelease;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLeftSpellRelease();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLeftSpellRelease()
{
    BSFixedString_ctor_char(&FixedStrings_strLeftSpellRelease, "MLh_SpellFire_Event");
    atexit_atonexit(atexit_FixedStrings_strLeftSpellRelease);
}
}   // namespace ns_init_FixedStrings_strLeftSpellRelease

// @f4 0x1429b0d20  shared/misc/GlobalFunc.cpp:1642
namespace ns_init_FixedStrings_strLeftWeaponSpeed {
class BSFixedString;

extern BSFixedString FixedStrings_strLeftWeaponSpeed;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLeftWeaponSpeed();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLeftWeaponSpeed()
{
    BSFixedString_ctor_char(&FixedStrings_strLeftWeaponSpeed, "leftWeaponSpeedMult");
    atexit_atonexit(atexit_FixedStrings_strLeftWeaponSpeed);
}
}   // namespace ns_init_FixedStrings_strLeftWeaponSpeed

// @f4 0x1429b0d50  shared/misc/GlobalFunc.cpp:1608
namespace ns_init_FixedStrings_strLightOff {
class BSFixedString;

extern BSFixedString FixedStrings_strLightOff;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLightOff();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLightOff()
{
    BSFixedString_ctor_char(&FixedStrings_strLightOff, "##LightOff");
    atexit_atonexit(atexit_FixedStrings_strLightOff);
}
}   // namespace ns_init_FixedStrings_strLightOff

// @f4 0x1429b0d80  shared/misc/GlobalFunc.cpp:1604
namespace ns_init_FixedStrings_strLightOn {
class BSFixedString;

extern BSFixedString FixedStrings_strLightOn;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLightOn();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLightOn()
{
    BSFixedString_ctor_char(&FixedStrings_strLightOn, "##LightOn");
    atexit_atonexit(atexit_FixedStrings_strLightOn);
}
}   // namespace ns_init_FixedStrings_strLightOn

// @f4 0x1429b0db0  shared/misc/GlobalFunc.cpp:1618
namespace ns_init_FixedStrings_strLimbNodeName {
class BSFixedString;

extern BSFixedString FixedStrings_strLimbNodeName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLimbNodeName();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLimbNodeName()
{
    BSFixedString_ctor_char(&FixedStrings_strLimbNodeName, "Severed Limbs");
    atexit_atonexit(atexit_FixedStrings_strLimbNodeName);
}
}   // namespace ns_init_FixedStrings_strLimbNodeName

// @f4 0x1429b0de0  shared/misc/GlobalFunc.cpp:1743
namespace ns_init_FixedStrings_strLookAtNode {
class BSFixedString;

extern BSFixedString FixedStrings_strLookAtNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLookAtNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLookAtNode()
{
    BSFixedString_ctor_char(&FixedStrings_strLookAtNode, "LookAtNode");
    atexit_atonexit(atexit_FixedStrings_strLookAtNode);
}
}   // namespace ns_init_FixedStrings_strLookAtNode

// @f4 0x1429b0e10  shared/misc/GlobalFunc.cpp:1678
namespace ns_init_FixedStrings_strLookAtOnGain {
class BSFixedString;

extern BSFixedString FixedStrings_strLookAtOnGain;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLookAtOnGain();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLookAtOnGain()
{
    BSFixedString_ctor_char(&FixedStrings_strLookAtOnGain, "LookAtOnGain");
    atexit_atonexit(atexit_FixedStrings_strLookAtOnGain);
}
}   // namespace ns_init_FixedStrings_strLookAtOnGain

// @f4 0x1429b0e40  shared/misc/GlobalFunc.cpp:1679
namespace ns_init_FixedStrings_strLookAtOnLeadIn {
class BSFixedString;

extern BSFixedString FixedStrings_strLookAtOnLeadIn;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLookAtOnLeadIn();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLookAtOnLeadIn()
{
    BSFixedString_ctor_char(&FixedStrings_strLookAtOnLeadIn, "LookAtOnLeadIn");
    atexit_atonexit(atexit_FixedStrings_strLookAtOnLeadIn);
}
}   // namespace ns_init_FixedStrings_strLookAtOnLeadIn

// @f4 0x1429b0e70  shared/misc/GlobalFunc.cpp:1684
namespace ns_init_FixedStrings_strLookAtOutOfRange {
class BSFixedString;

extern BSFixedString FixedStrings_strLookAtOutOfRange;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strLookAtOutOfRange();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strLookAtOutOfRange()
{
    BSFixedString_ctor_char(&FixedStrings_strLookAtOutOfRange, "LookAtOutOfRange");
    atexit_atonexit(atexit_FixedStrings_strLookAtOutOfRange);
}
}   // namespace ns_init_FixedStrings_strLookAtOutOfRange

// @f4 0x1429b0ea0  shared/misc/GlobalFunc.cpp:1580
namespace ns_init_FixedStrings_strMaceBone {
class BSFixedString;

extern BSFixedString FixedStrings_strMaceBone;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strMaceBone();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strMaceBone()
{
    BSFixedString_ctor_char(&FixedStrings_strMaceBone, "WeaponMace");
    atexit_atonexit(atexit_FixedStrings_strMaceBone);
}
}   // namespace ns_init_FixedStrings_strMaceBone

// @f4 0x1429b0ed0  shared/misc/GlobalFunc.cpp:1612
namespace ns_init_FixedStrings_strMagicLeft {
class BSFixedString;

extern BSFixedString FixedStrings_strMagicLeft;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strMagicLeft();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strMagicLeft()
{
    BSFixedString_ctor_char(&FixedStrings_strMagicLeft, "MagicLeft");
    atexit_atonexit(atexit_FixedStrings_strMagicLeft);
}
}   // namespace ns_init_FixedStrings_strMagicLeft

// @f4 0x1429b0f00  shared/misc/GlobalFunc.cpp:1614
namespace ns_init_FixedStrings_strMagicOther {
class BSFixedString;

extern BSFixedString FixedStrings_strMagicOther;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strMagicOther();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strMagicOther()
{
    BSFixedString_ctor_char(&FixedStrings_strMagicOther, "MagicOther");
    atexit_atonexit(atexit_FixedStrings_strMagicOther);
}
}   // namespace ns_init_FixedStrings_strMagicOther

// @f4 0x1429b0f30  shared/misc/GlobalFunc.cpp:1613
namespace ns_init_FixedStrings_strMagicRight {
class BSFixedString;

extern BSFixedString FixedStrings_strMagicRight;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strMagicRight();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strMagicRight()
{
    BSFixedString_ctor_char(&FixedStrings_strMagicRight, "MagicRight");
    atexit_atonexit(atexit_FixedStrings_strMagicRight);
}
}   // namespace ns_init_FixedStrings_strMagicRight

// @f4 0x1429b0f60  shared/misc/GlobalFunc.cpp:1763
namespace ns_init_FixedStrings_strMantleDistance {
class BSFixedString;

extern BSFixedString FixedStrings_strMantleDistance;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strMantleDistance();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strMantleDistance()
{
    BSFixedString_ctor_char(&FixedStrings_strMantleDistance, "fVaultDistance");
    atexit_atonexit(atexit_FixedStrings_strMantleDistance);
}
}   // namespace ns_init_FixedStrings_strMantleDistance

// @f4 0x1429b0f90  shared/misc/GlobalFunc.cpp:1762
namespace ns_init_FixedStrings_strMantleHeight {
class BSFixedString;

extern BSFixedString FixedStrings_strMantleHeight;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strMantleHeight();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strMantleHeight()
{
    BSFixedString_ctor_char(&FixedStrings_strMantleHeight, "fVaultHeight");
    atexit_atonexit(atexit_FixedStrings_strMantleHeight);
}
}   // namespace ns_init_FixedStrings_strMantleHeight

// @f4 0x1429b0fc0  shared/misc/GlobalFunc.cpp:1588
namespace ns_init_FixedStrings_strMarkerSource {
class BSFixedString;

extern BSFixedString FixedStrings_strMarkerSource;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strMarkerSource();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strMarkerSource()
{
    BSFixedString_ctor_char(&FixedStrings_strMarkerSource, "MarkerSource");
    atexit_atonexit(atexit_FixedStrings_strMarkerSource);
}
}   // namespace ns_init_FixedStrings_strMarkerSource

// @f4 0x1429b0ff0  shared/misc/GlobalFunc.cpp:1589
namespace ns_init_FixedStrings_strMarkerTarget {
class BSFixedString;

extern BSFixedString FixedStrings_strMarkerTarget;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strMarkerTarget();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strMarkerTarget()
{
    BSFixedString_ctor_char(&FixedStrings_strMarkerTarget, "MarkerTarget");
    atexit_atonexit(atexit_FixedStrings_strMarkerTarget);
}
}   // namespace ns_init_FixedStrings_strMarkerTarget

// @f4 0x1429b1020  shared/misc/GlobalFunc.cpp:1653
namespace ns_init_FixedStrings_strMaxHeadTrackAngle {
class BSFixedString;

extern BSFixedString FixedStrings_strMaxHeadTrackAngle;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strMaxHeadTrackAngle();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strMaxHeadTrackAngle()
{
    BSFixedString_ctor_char(&FixedStrings_strMaxHeadTrackAngle, "LookAtHeadingMaxAngle");
    atexit_atonexit(atexit_FixedStrings_strMaxHeadTrackAngle);
}
}   // namespace ns_init_FixedStrings_strMaxHeadTrackAngle

// @f4 0x1429b1050  shared/misc/GlobalFunc.cpp:1569
namespace ns_init_FixedStrings_strModelSwapNode {
class BSFixedString;

extern BSFixedString FixedStrings_strModelSwapNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strModelSwapNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strModelSwapNode()
{
    BSFixedString_ctor_char(&FixedStrings_strModelSwapNode, "ModelSwapNode");
    atexit_atonexit(atexit_FixedStrings_strModelSwapNode);
}
}   // namespace ns_init_FixedStrings_strModelSwapNode

// @f4 0x1429b1080  shared/misc/GlobalFunc.cpp:1664
namespace ns_init_FixedStrings_strMovementDirection {
class BSFixedString;

extern BSFixedString FixedStrings_strMovementDirection;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strMovementDirection();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strMovementDirection()
{
    BSFixedString_ctor_char(&FixedStrings_strMovementDirection, "MovementDirection");
    atexit_atonexit(atexit_FixedStrings_strMovementDirection);
}
}   // namespace ns_init_FixedStrings_strMovementDirection

// @f4 0x1429b10b0  shared/misc/GlobalFunc.cpp:1605
class BSFixedString;

extern BSFixedString FixedStrings_strNifRound;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strNifRound();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strNifRound()
{
    BSFixedString_ctor_char(&FixedStrings_strNifRound, "##NifRound");
    atexit_atonexit(atexit_FixedStrings_strNifRound);
}

// @f4 0x1429b10e0  shared/misc/GlobalFunc.cpp:1691
namespace ns_init_FixedStrings_strObjectActivated {
class BSFixedString;

extern BSFixedString FixedStrings_strObjectActivated;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strObjectActivated();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strObjectActivated()
{
    BSFixedString_ctor_char(&FixedStrings_strObjectActivated, "ObjectActivated");
    atexit_atonexit(atexit_FixedStrings_strObjectActivated);
}
}   // namespace ns_init_FixedStrings_strObjectActivated

// @f4 0x1429b1110  shared/misc/GlobalFunc.cpp:1571
namespace ns_init_FixedStrings_strOpenString {
class BSFixedString;

extern BSFixedString FixedStrings_strOpenString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strOpenString();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strOpenString()
{
    BSFixedString_ctor_char(&FixedStrings_strOpenString, "Open");
    atexit_atonexit(atexit_FixedStrings_strOpenString);
}
}   // namespace ns_init_FixedStrings_strOpenString

// @f4 0x1429b1140  shared/misc/GlobalFunc.cpp:1755
namespace ns_init_FixedStrings_strOriginPointString {
class BSFixedString;

extern BSFixedString FixedStrings_strOriginPointString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strOriginPointString();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strOriginPointString()
{
    BSFixedString_ctor_char(&FixedStrings_strOriginPointString, "P-WS-Origin");
    atexit_atonexit(atexit_FixedStrings_strOriginPointString);
}
}   // namespace ns_init_FixedStrings_strOriginPointString

// @f4 0x1429b1170  shared/misc/GlobalFunc.cpp:1693
namespace ns_init_FixedStrings_strPairedKillTarget {
class BSFixedString;

extern BSFixedString FixedStrings_strPairedKillTarget;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strPairedKillTarget();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strPairedKillTarget()
{
    BSFixedString_ctor_char(&FixedStrings_strPairedKillTarget, "PairedKillTarget");
    atexit_atonexit(atexit_FixedStrings_strPairedKillTarget);
}
}   // namespace ns_init_FixedStrings_strPairedKillTarget

// @f4 0x1429b11a0  shared/misc/GlobalFunc.cpp:1728
namespace ns_init_FixedStrings_strPartialCover {
class BSFixedString;

extern BSFixedString FixedStrings_strPartialCover;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strPartialCover();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strPartialCover()
{
    BSFixedString_ctor_char(&FixedStrings_strPartialCover, "bPartialCover");
    atexit_atonexit(atexit_FixedStrings_strPartialCover);
}
}   // namespace ns_init_FixedStrings_strPartialCover

// @f4 0x1429b11d0  shared/misc/GlobalFunc.cpp:1617
namespace ns_init_FixedStrings_strPerchFireNode {
class BSFixedString;

extern BSFixedString FixedStrings_strPerchFireNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strPerchFireNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strPerchFireNode()
{
    BSFixedString_ctor_char(&FixedStrings_strPerchFireNode, "PerchFireNode");
    atexit_atonexit(atexit_FixedStrings_strPerchFireNode);
}
}   // namespace ns_init_FixedStrings_strPerchFireNode

// @f4 0x1429b1200  shared/misc/GlobalFunc.cpp:1596
namespace ns_init_FixedStrings_strPermanentDecal {
class BSFixedString;

extern BSFixedString FixedStrings_strPermanentDecal;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strPermanentDecal();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strPermanentDecal()
{
    BSFixedString_ctor_char(&FixedStrings_strPermanentDecal, "Permanent Decal");
    atexit_atonexit(atexit_FixedStrings_strPermanentDecal);
}
}   // namespace ns_init_FixedStrings_strPermanentDecal

// @f4 0x1429b1230  shared/misc/GlobalFunc.cpp:1704
namespace ns_init_FixedStrings_strPickup {
class BSFixedString;

extern BSFixedString FixedStrings_strPickup;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strPickup();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strPickup()
{
    BSFixedString_ctor_char(&FixedStrings_strPickup, "PickUp");
    atexit_atonexit(atexit_FixedStrings_strPickup);
}
}   // namespace ns_init_FixedStrings_strPickup

// @f4 0x1429b1260  shared/misc/GlobalFunc.cpp:1599
namespace ns_init_FixedStrings_strPinnedLimb {
class BSFixedString;

extern BSFixedString FixedStrings_strPinnedLimb;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strPinnedLimb();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strPinnedLimb()
{
    BSFixedString_ctor_char(&FixedStrings_strPinnedLimb, "PinnedLimb");
    atexit_atonexit(atexit_FixedStrings_strPinnedLimb);
}
}   // namespace ns_init_FixedStrings_strPinnedLimb

// @f4 0x1429b1290  shared/misc/GlobalFunc.cpp:1652
namespace ns_init_FixedStrings_strPlayerResponse {
class BSFixedString;

extern BSFixedString FixedStrings_strPlayerResponse;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strPlayerResponse();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strPlayerResponse()
{
    BSFixedString_ctor_char(&FixedStrings_strPlayerResponse, "PlayerCharacterResponse");
    atexit_atonexit(atexit_FixedStrings_strPlayerResponse);
}
}   // namespace ns_init_FixedStrings_strPlayerResponse

// @f4 0x1429b12c0  shared/misc/GlobalFunc.cpp:1753
namespace ns_init_FixedStrings_strPowered {
class BSFixedString;

extern BSFixedString FixedStrings_strPowered;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strPowered();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strPowered()
{
    BSFixedString_ctor_char(&FixedStrings_strPowered, "Powered");
    atexit_atonexit(atexit_FixedStrings_strPowered);
}
}   // namespace ns_init_FixedStrings_strPowered

// @f4 0x1429b12f0  shared/misc/GlobalFunc.cpp:1669
namespace ns_init_FixedStrings_strPreHitFrame {
class BSFixedString;

extern BSFixedString FixedStrings_strPreHitFrame;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strPreHitFrame();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strPreHitFrame()
{
    BSFixedString_ctor_char(&FixedStrings_strPreHitFrame, "preHitFrame");
    atexit_atonexit(atexit_FixedStrings_strPreHitFrame);
}
}   // namespace ns_init_FixedStrings_strPreHitFrame

// @f4 0x1429b1320  shared/misc/GlobalFunc.cpp:1574
namespace ns_init_FixedStrings_strPrn {
extern unsigned char FixedStrings_strPrn[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_FixedStrings_strPrn();

void init_FixedStrings_strPrn()
{
    BSFixedString_ctor_char(FixedStrings_strPrn, "Prn");
    atexit_atonexit(atexit_FixedStrings_strPrn);
}
}   // namespace ns_init_FixedStrings_strPrn

// @f4 0x1429b1350  shared/misc/GlobalFunc.cpp:1601
namespace ns_init_FixedStrings_strProjectileNode {
class BSFixedString;

extern BSFixedString FixedStrings_strProjectileNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strProjectileNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strProjectileNode()
{
    BSFixedString_ctor_char(&FixedStrings_strProjectileNode, "ProjectileNode");
    atexit_atonexit(atexit_FixedStrings_strProjectileNode);
}
}   // namespace ns_init_FixedStrings_strProjectileNode

// @f4 0x1429b1380  shared/misc/GlobalFunc.cpp:1584
namespace ns_init_FixedStrings_strQuiverBone {
class BSFixedString;

extern BSFixedString FixedStrings_strQuiverBone;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strQuiverBone();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strQuiverBone()
{
    BSFixedString_ctor_char(&FixedStrings_strQuiverBone, "Quiver");
    atexit_atonexit(atexit_FixedStrings_strQuiverBone);
}
}   // namespace ns_init_FixedStrings_strQuiverBone

// @f4 0x1429b13b0  shared/misc/GlobalFunc.cpp:1598
namespace ns_init_FixedStrings_strRaceHeadSkinned {
extern void* RACE_HEAD_NODE_NAME_SKINNED;
extern unsigned char FixedStrings_strRaceHeadSkinned[];

void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_FixedStrings_strRaceHeadSkinned();

void init_FixedStrings_strRaceHeadSkinned()
{
    BSFixedString_ctor_char(FixedStrings_strRaceHeadSkinned, RACE_HEAD_NODE_NAME_SKINNED);
    atexit_atonexit(atexit_FixedStrings_strRaceHeadSkinned);
}
}   // namespace ns_init_FixedStrings_strRaceHeadSkinned

// @f4 0x1429b13e0  shared/misc/GlobalFunc.cpp:1570
namespace ns_init_FixedStrings_strRefAttachNode {
class BSFixedString;

extern BSFixedString FixedStrings_strRefAttachNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strRefAttachNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strRefAttachNode()
{
    BSFixedString_ctor_char(&FixedStrings_strRefAttachNode, "REF_ATTACH_NODE");
    atexit_atonexit(atexit_FixedStrings_strRefAttachNode);
}
}   // namespace ns_init_FixedStrings_strRefAttachNode

// @f4 0x1429b1410  shared/misc/GlobalFunc.cpp:1739
namespace ns_init_FixedStrings_strReloadComplete {
class BSFixedString;

extern BSFixedString FixedStrings_strReloadComplete;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strReloadComplete();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strReloadComplete()
{
    BSFixedString_ctor_char(&FixedStrings_strReloadComplete, "ReloadComplete");
    atexit_atonexit(atexit_FixedStrings_strReloadComplete);
}
}   // namespace ns_init_FixedStrings_strReloadComplete

// @f4 0x1429b1440  shared/misc/GlobalFunc.cpp:1738
namespace ns_init_FixedStrings_strReloadEnd {
class BSFixedString;

extern BSFixedString FixedStrings_strReloadEnd;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strReloadEnd();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strReloadEnd()
{
    BSFixedString_ctor_char(&FixedStrings_strReloadEnd, "ReloadEnd");
    atexit_atonexit(atexit_FixedStrings_strReloadEnd);
}
}   // namespace ns_init_FixedStrings_strReloadEnd

// @f4 0x1429b1470  shared/misc/GlobalFunc.cpp:1731
namespace ns_init_FixedStrings_strReloadSpeedMult {
class BSFixedString;

extern BSFixedString FixedStrings_strReloadSpeedMult;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strReloadSpeedMult();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strReloadSpeedMult()
{
    BSFixedString_ctor_char(&FixedStrings_strReloadSpeedMult, "ReloadSpeedMult");
    atexit_atonexit(atexit_FixedStrings_strReloadSpeedMult);
}
}   // namespace ns_init_FixedStrings_strReloadSpeedMult

// @f4 0x1429b14a0  shared/misc/GlobalFunc.cpp:1646
namespace ns_init_FixedStrings_strRightGraphName {
class BSFixedString;

extern BSFixedString FixedStrings_strRightGraphName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strRightGraphName();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strRightGraphName()
{
    BSFixedString_ctor_char(&FixedStrings_strRightGraphName, "bRightHand");
    atexit_atonexit(atexit_FixedStrings_strRightGraphName);
}
}   // namespace ns_init_FixedStrings_strRightGraphName

// @f4 0x1429b14d0  shared/misc/GlobalFunc.cpp:1611
namespace ns_init_FixedStrings_strRightMagicNode {
extern unsigned char FixedStrings_strRightMagicNode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_FixedStrings_strRightMagicNode();

void init_FixedStrings_strRightMagicNode()
{
    BSFixedString_ctor_char(FixedStrings_strRightMagicNode, "NPC R MagicNode [RMag]");
    atexit_atonexit(atexit_FixedStrings_strRightMagicNode);
}
}   // namespace ns_init_FixedStrings_strRightMagicNode

// @f4 0x1429b1500  shared/misc/GlobalFunc.cpp:1656
namespace ns_init_FixedStrings_strRightSpellRelease {
class BSFixedString;

extern BSFixedString FixedStrings_strRightSpellRelease;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strRightSpellRelease();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strRightSpellRelease()
{
    BSFixedString_ctor_char(&FixedStrings_strRightSpellRelease, "MRh_SpellFire_Event");
    atexit_atonexit(atexit_FixedStrings_strRightSpellRelease);
}
}   // namespace ns_init_FixedStrings_strRightSpellRelease

// @f4 0x1429b1530  shared/misc/GlobalFunc.cpp:1668
namespace ns_init_FixedStrings_strRimod {
class BSFixedString;

extern BSFixedString FixedStrings_strRimod;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strRimod();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strRimod()
{
    BSFixedString_ctor_char(&FixedStrings_strRimod, "Rimod");
    atexit_atonexit(atexit_FixedStrings_strRimod);
}
}   // namespace ns_init_FixedStrings_strRimod

// @f4 0x1429b1560  shared/misc/GlobalFunc.cpp:1756
namespace ns_init_FixedStrings_strRotationPointString {
class BSFixedString;

extern BSFixedString FixedStrings_strRotationPointString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strRotationPointString();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strRotationPointString()
{
    BSFixedString_ctor_char(&FixedStrings_strRotationPointString, "P-WS-Rotation");
    atexit_atonexit(atexit_FixedStrings_strRotationPointString);
}
}   // namespace ns_init_FixedStrings_strRotationPointString

// @f4 0x1429b1590  shared/misc/GlobalFunc.cpp:1606
namespace ns_init_FixedStrings_strScb {
extern unsigned char FixedStrings_strScb[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_FixedStrings_strScb();

void init_FixedStrings_strScb()
{
    BSFixedString_ctor_char(FixedStrings_strScb, "Scb");
    atexit_atonexit(atexit_FixedStrings_strScb);
}
}   // namespace ns_init_FixedStrings_strScb

// @f4 0x1429b15c0  shared/misc/GlobalFunc.cpp:1717
namespace ns_init_FixedStrings_strSecondSyncFootLeftEvent {
class BSFixedString;

extern BSFixedString FixedStrings_strSecondSyncFootLeftEvent;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSecondSyncFootLeftEvent();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSecondSyncFootLeftEvent()
{
    BSFixedString_ctor_char(&FixedStrings_strSecondSyncFootLeftEvent, "SyncLeft2");
    atexit_atonexit(atexit_FixedStrings_strSecondSyncFootLeftEvent);
}
}   // namespace ns_init_FixedStrings_strSecondSyncFootLeftEvent

// @f4 0x1429b15f0  shared/misc/GlobalFunc.cpp:1718
namespace ns_init_FixedStrings_strSecondSyncFootRightEvent {
class BSFixedString;

extern BSFixedString FixedStrings_strSecondSyncFootRightEvent;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSecondSyncFootRightEvent();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSecondSyncFootRightEvent()
{
    BSFixedString_ctor_char(&FixedStrings_strSecondSyncFootRightEvent, "SyncRight2");
    atexit_atonexit(atexit_FixedStrings_strSecondSyncFootRightEvent);
}
}   // namespace ns_init_FixedStrings_strSecondSyncFootRightEvent

// @f4 0x1429b1620  shared/misc/GlobalFunc.cpp:1581
namespace ns_init_FixedStrings_strShieldBone {
class BSFixedString;

extern BSFixedString FixedStrings_strShieldBone;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strShieldBone();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strShieldBone()
{
    BSFixedString_ctor_char(&FixedStrings_strShieldBone, "Shield");
    atexit_atonexit(atexit_FixedStrings_strShieldBone);
}
}   // namespace ns_init_FixedStrings_strShieldBone

// @f4 0x1429b1650  shared/misc/GlobalFunc.cpp:1747
namespace ns_init_FixedStrings_strSightedSpeedMult {
class BSFixedString;

extern BSFixedString FixedStrings_strSightedSpeedMult;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSightedSpeedMult();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSightedSpeedMult()
{
    BSFixedString_ctor_char(&FixedStrings_strSightedSpeedMult, "SightedSpeedMult");
    atexit_atonexit(atexit_FixedStrings_strSightedSpeedMult);
}
}   // namespace ns_init_FixedStrings_strSightedSpeedMult

// @f4 0x1429b1680  shared/misc/GlobalFunc.cpp:1757
namespace ns_init_FixedStrings_strSinkMaxPointString {
class BSFixedString;

extern BSFixedString FixedStrings_strSinkMaxPointString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSinkMaxPointString();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSinkMaxPointString()
{
    BSFixedString_ctor_char(&FixedStrings_strSinkMaxPointString, "P-WS-SinkMax");
    atexit_atonexit(atexit_FixedStrings_strSinkMaxPointString);
}
}   // namespace ns_init_FixedStrings_strSinkMaxPointString

// @f4 0x1429b16b0  shared/misc/GlobalFunc.cpp:1567
namespace ns_init_FixedStrings_strSkinnedDecalNode {
class BSFixedString;

extern BSFixedString FixedStrings_strSkinnedDecalNode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSkinnedDecalNode();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSkinnedDecalNode()
{
    BSFixedString_ctor_char(&FixedStrings_strSkinnedDecalNode, "Skinned Decal Node");
    atexit_atonexit(atexit_FixedStrings_strSkinnedDecalNode);
}
}   // namespace ns_init_FixedStrings_strSkinnedDecalNode

// @f4 0x1429b16e0  shared/misc/GlobalFunc.cpp:1764
namespace ns_init_FixedStrings_strSnapToDirectAtTarget {
class BSFixedString;

extern BSFixedString FixedStrings_strSnapToDirectAtTarget;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSnapToDirectAtTarget();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSnapToDirectAtTarget()
{
    BSFixedString_ctor_char(&FixedStrings_strSnapToDirectAtTarget, "SnapToDirectAtTarget");
    atexit_atonexit(atexit_FixedStrings_strSnapToDirectAtTarget);
}
}   // namespace ns_init_FixedStrings_strSnapToDirectAtTarget

// @f4 0x1429b1710  shared/misc/GlobalFunc.cpp:1566
namespace ns_init_FixedStrings_strSoundMarker {
class BSFixedString;

extern BSFixedString FixedStrings_strSoundMarker;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSoundMarker();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSoundMarker()
{
    BSFixedString_ctor_char(&FixedStrings_strSoundMarker, "Sound Marker");
    atexit_atonexit(atexit_FixedStrings_strSoundMarker);
}
}   // namespace ns_init_FixedStrings_strSoundMarker

// @f4 0x1429b1740  shared/misc/GlobalFunc.cpp:1564
namespace ns_init_FixedStrings_strSpecialIdle_AreaEffect {
class BSFixedString;

extern BSFixedString FixedStrings_strSpecialIdle_AreaEffect;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSpecialIdle_AreaEffect();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSpecialIdle_AreaEffect()
{
    BSFixedString_ctor_char(&FixedStrings_strSpecialIdle_AreaEffect, "SpecialIdle_AreaEffect");
    atexit_atonexit(atexit_FixedStrings_strSpecialIdle_AreaEffect);
}
}   // namespace ns_init_FixedStrings_strSpecialIdle_AreaEffect

// @f4 0x1429b1770  shared/misc/GlobalFunc.cpp:1675
namespace ns_init_FixedStrings_strSpeed {
class BSFixedString;

extern BSFixedString FixedStrings_strSpeed;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSpeed();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSpeed()
{
    BSFixedString_ctor_char(&FixedStrings_strSpeed, "Speed");
    atexit_atonexit(atexit_FixedStrings_strSpeed);
}
}   // namespace ns_init_FixedStrings_strSpeed

// @f4 0x1429b17a0  shared/misc/GlobalFunc.cpp:1681
namespace ns_init_FixedStrings_strSpeedSampled {
class BSFixedString;

extern BSFixedString FixedStrings_strSpeedSampled;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSpeedSampled();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSpeedSampled()
{
    BSFixedString_ctor_char(&FixedStrings_strSpeedSampled, "SpeedSampled");
    atexit_atonexit(atexit_FixedStrings_strSpeedSampled);
}
}   // namespace ns_init_FixedStrings_strSpeedSampled

// @f4 0x1429b17d0  shared/misc/GlobalFunc.cpp:1682
namespace ns_init_FixedStrings_strSpeedSmoothed {
class BSFixedString;

extern BSFixedString FixedStrings_strSpeedSmoothed;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSpeedSmoothed();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSpeedSmoothed()
{
    BSFixedString_ctor_char(&FixedStrings_strSpeedSmoothed, "SpeedSmoothed");
    atexit_atonexit(atexit_FixedStrings_strSpeedSmoothed);
}
}   // namespace ns_init_FixedStrings_strSpeedSmoothed

// @f4 0x1429b1800  shared/misc/GlobalFunc.cpp:1666
namespace ns_init_FixedStrings_strStaggerDirection {
class BSFixedString;

extern BSFixedString FixedStrings_strStaggerDirection;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strStaggerDirection();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strStaggerDirection()
{
    BSFixedString_ctor_char(&FixedStrings_strStaggerDirection, "staggerDirection");
    atexit_atonexit(atexit_FixedStrings_strStaggerDirection);
}
}   // namespace ns_init_FixedStrings_strStaggerDirection

// @f4 0x1429b1830  shared/misc/GlobalFunc.cpp:1665
namespace ns_init_FixedStrings_strStaggerMagnitude {
class BSFixedString;

extern BSFixedString FixedStrings_strStaggerMagnitude;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strStaggerMagnitude();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strStaggerMagnitude()
{
    BSFixedString_ctor_char(&FixedStrings_strStaggerMagnitude, "staggerMagnitude");
    atexit_atonexit(atexit_FixedStrings_strStaggerMagnitude);
}
}   // namespace ns_init_FixedStrings_strStaggerMagnitude

// @f4 0x1429b1860  shared/misc/GlobalFunc.cpp:1660
namespace ns_init_FixedStrings_strStopEffect {
class BSFixedString;

extern BSFixedString FixedStrings_strStopEffect;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strStopEffect();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strStopEffect()
{
    BSFixedString_ctor_char(&FixedStrings_strStopEffect, "StopEffect");
    atexit_atonexit(atexit_FixedStrings_strStopEffect);
}
}   // namespace ns_init_FixedStrings_strStopEffect

// @f4 0x1429b1890  shared/misc/GlobalFunc.cpp:1733
namespace ns_init_FixedStrings_strStumpGeomName {
class BSFixedString;

extern BSFixedString FixedStrings_strStumpGeomName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strStumpGeomName();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strStumpGeomName()
{
    BSFixedString_ctor_char(&FixedStrings_strStumpGeomName, "Stump");
    atexit_atonexit(atexit_FixedStrings_strStumpGeomName);
}
}   // namespace ns_init_FixedStrings_strStumpGeomName

// @f4 0x1429b18c0  shared/misc/GlobalFunc.cpp:1577
namespace ns_init_FixedStrings_strSwordBone {
class BSFixedString;

extern BSFixedString FixedStrings_strSwordBone;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSwordBone();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSwordBone()
{
    BSFixedString_ctor_char(&FixedStrings_strSwordBone, "WeaponSword");
    atexit_atonexit(atexit_FixedStrings_strSwordBone);
}
}   // namespace ns_init_FixedStrings_strSwordBone

// @f4 0x1429b18f0  shared/misc/GlobalFunc.cpp:1715
namespace ns_init_FixedStrings_strSyncFootLeftEvent {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncFootLeftEvent;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSyncFootLeftEvent();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSyncFootLeftEvent()
{
    BSFixedString_ctor_char(&FixedStrings_strSyncFootLeftEvent, "SyncLeft");
    atexit_atonexit(atexit_FixedStrings_strSyncFootLeftEvent);
}
}   // namespace ns_init_FixedStrings_strSyncFootLeftEvent

// @f4 0x1429b1920  shared/misc/GlobalFunc.cpp:1716
namespace ns_init_FixedStrings_strSyncFootRightEvent {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncFootRightEvent;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSyncFootRightEvent();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSyncFootRightEvent()
{
    BSFixedString_ctor_char(&FixedStrings_strSyncFootRightEvent, "SyncRight");
    atexit_atonexit(atexit_FixedStrings_strSyncFootRightEvent);
}
}   // namespace ns_init_FixedStrings_strSyncFootRightEvent

// @f4 0x1429b1950  shared/misc/GlobalFunc.cpp:1685
namespace ns_init_FixedStrings_strSyncForwardState {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncForwardState;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSyncForwardState();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSyncForwardState()
{
    BSFixedString_ctor_char(&FixedStrings_strSyncForwardState, "iSyncForwardState");
    atexit_atonexit(atexit_FixedStrings_strSyncForwardState);
}
}   // namespace ns_init_FixedStrings_strSyncForwardState

// @f4 0x1429b1980  shared/misc/GlobalFunc.cpp:1736
namespace ns_init_FixedStrings_strSyncGunDown {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncGunDown;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSyncGunDown();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSyncGunDown()
{
    BSFixedString_ctor_char(&FixedStrings_strSyncGunDown, "iSyncGunDown");
    atexit_atonexit(atexit_FixedStrings_strSyncGunDown);
}
}   // namespace ns_init_FixedStrings_strSyncGunDown

// @f4 0x1429b19b0  shared/misc/GlobalFunc.cpp:1751
namespace ns_init_FixedStrings_strSyncJumpState {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncJumpState;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSyncJumpState();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSyncJumpState()
{
    BSFixedString_ctor_char(&FixedStrings_strSyncJumpState, "iSyncJumpState");
    atexit_atonexit(atexit_FixedStrings_strSyncJumpState);
}
}   // namespace ns_init_FixedStrings_strSyncJumpState

// @f4 0x1429b19e0  shared/misc/GlobalFunc.cpp:1632
namespace ns_init_FixedStrings_strSyncLocomotionState {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncLocomotionState;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSyncLocomotionState();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSyncLocomotionState()
{
    BSFixedString_ctor_char(&FixedStrings_strSyncLocomotionState, "iSyncIdleLocomotion");
    atexit_atonexit(atexit_FixedStrings_strSyncLocomotionState);
}
}   // namespace ns_init_FixedStrings_strSyncLocomotionState

// @f4 0x1429b1a10  shared/misc/GlobalFunc.cpp:1686
namespace ns_init_FixedStrings_strSyncSightedState {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncSightedState;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSyncSightedState();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSyncSightedState()
{
    BSFixedString_ctor_char(&FixedStrings_strSyncSightedState, "iSyncSightedState");
    atexit_atonexit(atexit_FixedStrings_strSyncSightedState);
}
}   // namespace ns_init_FixedStrings_strSyncSightedState

// @f4 0x1429b1a40  shared/misc/GlobalFunc.cpp:1687
namespace ns_init_FixedStrings_strSyncStrafeState {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncStrafeState;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSyncStrafeState();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSyncStrafeState()
{
    BSFixedString_ctor_char(&FixedStrings_strSyncStrafeState, "iSyncStrafeState");
    atexit_atonexit(atexit_FixedStrings_strSyncStrafeState);
}
}   // namespace ns_init_FixedStrings_strSyncStrafeState

// @f4 0x1429b1a70  shared/misc/GlobalFunc.cpp:1752
namespace ns_init_FixedStrings_strSyncSwimState {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncSwimState;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSyncSwimState();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSyncSwimState()
{
    BSFixedString_ctor_char(&FixedStrings_strSyncSwimState, "iSyncSwimState");
    atexit_atonexit(atexit_FixedStrings_strSyncSwimState);
}
}   // namespace ns_init_FixedStrings_strSyncSwimState

// @f4 0x1429b1aa0  shared/misc/GlobalFunc.cpp:1633
namespace ns_init_FixedStrings_strSyncTurnState {
class BSFixedString;

extern BSFixedString FixedStrings_strSyncTurnState;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strSyncTurnState();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strSyncTurnState()
{
    BSFixedString_ctor_char(&FixedStrings_strSyncTurnState, "iSyncTurnState");
    atexit_atonexit(atexit_FixedStrings_strSyncTurnState);
}
}   // namespace ns_init_FixedStrings_strSyncTurnState

// @f4 0x1429b1ad0  shared/misc/GlobalFunc.cpp:1603
namespace ns_init_FixedStrings_strTorchFire {
class BSFixedString;

extern BSFixedString FixedStrings_strTorchFire;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strTorchFire();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strTorchFire()
{
    BSFixedString_ctor_char(&FixedStrings_strTorchFire, "TorchFire");
    atexit_atonexit(atexit_FixedStrings_strTorchFire);
}
}   // namespace ns_init_FixedStrings_strTorchFire

// @f4 0x1429b1b00  shared/misc/GlobalFunc.cpp:1737
namespace ns_init_FixedStrings_strTunneling {
class BSFixedString;

extern BSFixedString FixedStrings_strTunneling;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strTunneling();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strTunneling()
{
    BSFixedString_ctor_char(&FixedStrings_strTunneling, "bTunneling");
    atexit_atonexit(atexit_FixedStrings_strTunneling);
}
}   // namespace ns_init_FixedStrings_strTunneling

// @f4 0x1429b1b30  shared/misc/GlobalFunc.cpp:1676
namespace ns_init_FixedStrings_strTurnDelta {
class BSFixedString;

extern BSFixedString FixedStrings_strTurnDelta;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strTurnDelta();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strTurnDelta()
{
    BSFixedString_ctor_char(&FixedStrings_strTurnDelta, "TurnDelta");
    atexit_atonexit(atexit_FixedStrings_strTurnDelta);
}
}   // namespace ns_init_FixedStrings_strTurnDelta

// @f4 0x1429b1b60  shared/misc/GlobalFunc.cpp:1677
namespace ns_init_FixedStrings_strTurnDeltaSmoothed {
class BSFixedString;

extern BSFixedString FixedStrings_strTurnDeltaSmoothed;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strTurnDeltaSmoothed();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strTurnDeltaSmoothed()
{
    BSFixedString_ctor_char(&FixedStrings_strTurnDeltaSmoothed, "TurnDeltaSmoothed");
    atexit_atonexit(atexit_FixedStrings_strTurnDeltaSmoothed);
}
}   // namespace ns_init_FixedStrings_strTurnDeltaSmoothed

// @f4 0x1429b1b90  shared/misc/GlobalFunc.cpp:1706
namespace ns_init_FixedStrings_strTweenEndEvent {
class BSFixedString;

extern BSFixedString FixedStrings_strTweenEndEvent;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strTweenEndEvent();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strTweenEndEvent()
{
    BSFixedString_ctor_char(&FixedStrings_strTweenEndEvent, "PathTweenerEnd");
    atexit_atonexit(atexit_FixedStrings_strTweenEndEvent);
}
}   // namespace ns_init_FixedStrings_strTweenEndEvent

// @f4 0x1429b1bc0  shared/misc/GlobalFunc.cpp:1661
namespace ns_init_FixedStrings_strTweenPosition {
struct FixedString;

extern FixedString FixedStrings_strTweenPosition;

void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_FixedStrings_strTweenPosition();
int atexit_atonexit(void (*cleanup)());

int init_FixedStrings_strTweenPosition()
{
    BSFixedString_ctor_char(&FixedStrings_strTweenPosition, "TweenPosition");
    return atexit_atonexit(atexit_FixedStrings_strTweenPosition);
}
}   // namespace ns_init_FixedStrings_strTweenPosition

// @f4 0x1429b1bf0  shared/misc/GlobalFunc.cpp:1708
namespace ns_init_FixedStrings_strTweenRotateEndEvent {
class BSFixedString;

extern BSFixedString FixedStrings_strTweenRotateEndEvent;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strTweenRotateEndEvent();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strTweenRotateEndEvent()
{
    BSFixedString_ctor_char(&FixedStrings_strTweenRotateEndEvent, "PathTweenerRotateEnd");
    atexit_atonexit(atexit_FixedStrings_strTweenRotateEndEvent);
}
}   // namespace ns_init_FixedStrings_strTweenRotateEndEvent

// @f4 0x1429b1c20  shared/misc/GlobalFunc.cpp:1707
namespace ns_init_FixedStrings_strTweenRotateStartEvent {
class BSFixedString;

extern BSFixedString FixedStrings_strTweenRotateStartEvent;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strTweenRotateStartEvent();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strTweenRotateStartEvent()
{
    BSFixedString_ctor_char(&FixedStrings_strTweenRotateStartEvent, "PathTweenerRotateStart");
    atexit_atonexit(atexit_FixedStrings_strTweenRotateStartEvent);
}
}   // namespace ns_init_FixedStrings_strTweenRotateStartEvent

// @f4 0x1429b1c50  shared/misc/GlobalFunc.cpp:1662
namespace ns_init_FixedStrings_strTweenRotation {
class BSFixedString;

extern BSFixedString FixedStrings_strTweenRotation;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strTweenRotation();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strTweenRotation()
{
    BSFixedString_ctor_char(&FixedStrings_strTweenRotation, "TweenRotation");
    atexit_atonexit(atexit_FixedStrings_strTweenRotation);
}
}   // namespace ns_init_FixedStrings_strTweenRotation

// @f4 0x1429b1c80  shared/misc/GlobalFunc.cpp:1705
namespace ns_init_FixedStrings_strTweenStartEvent {
class BSFixedString;

extern BSFixedString FixedStrings_strTweenStartEvent;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strTweenStartEvent();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strTweenStartEvent()
{
    BSFixedString_ctor_char(&FixedStrings_strTweenStartEvent, "PathTweenerStart");
    atexit_atonexit(atexit_FixedStrings_strTweenStartEvent);
}
}   // namespace ns_init_FixedStrings_strTweenStartEvent

// @f4 0x1429b1cb0  shared/misc/GlobalFunc.cpp:1592
class BSFixedString;

extern BSFixedString FixedStrings_strUnequip;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strUnequip();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strUnequip()
{
    BSFixedString_ctor_char(&FixedStrings_strUnequip, "Unequip");
    atexit_atonexit(atexit_FixedStrings_strUnequip);
}

// @f4 0x1429b1ce0  shared/misc/GlobalFunc.cpp:1754
namespace ns_init_FixedStrings_strUnpowered {
class BSFixedString;

extern BSFixedString FixedStrings_strUnpowered;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strUnpowered();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strUnpowered()
{
    BSFixedString_ctor_char(&FixedStrings_strUnpowered, "Unpowered");
    atexit_atonexit(atexit_FixedStrings_strUnpowered);
}
}   // namespace ns_init_FixedStrings_strUnpowered

// @f4 0x1429b1d10  shared/misc/GlobalFunc.cpp:1607
namespace ns_init_FixedStrings_strUpperBody {
class BSFixedString;

extern BSFixedString FixedStrings_strUpperBody;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strUpperBody();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strUpperBody()
{
    BSFixedString_ctor_char(&FixedStrings_strUpperBody, "UpperBody");
    atexit_atonexit(atexit_FixedStrings_strUpperBody);
}
}   // namespace ns_init_FixedStrings_strUpperBody

// @f4 0x1429b1d40  shared/misc/GlobalFunc.cpp:1674
namespace ns_init_FixedStrings_strVelocityZ {
class BSFixedString;

extern BSFixedString FixedStrings_strVelocityZ;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strVelocityZ();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strVelocityZ()
{
    BSFixedString_ctor_char(&FixedStrings_strVelocityZ, "VelocityZ");
    atexit_atonexit(atexit_FixedStrings_strVelocityZ);
}
}   // namespace ns_init_FixedStrings_strVelocityZ

// @f4 0x1429b1d70  shared/misc/GlobalFunc.cpp:1657
namespace ns_init_FixedStrings_strVoiceRelease {
class BSFixedString;

extern BSFixedString FixedStrings_strVoiceRelease;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strVoiceRelease();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strVoiceRelease()
{
    BSFixedString_ctor_char(&FixedStrings_strVoiceRelease, "Voice_SpellFire_Event");
    atexit_atonexit(atexit_FixedStrings_strVoiceRelease);
}
}   // namespace ns_init_FixedStrings_strVoiceRelease

// @f4 0x1429b1da0  shared/misc/GlobalFunc.cpp:1639
namespace ns_init_FixedStrings_strWantSprint {
class BSFixedString;

extern BSFixedString FixedStrings_strWantSprint;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWantSprint();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWantSprint()
{
    BSFixedString_ctor_char(&FixedStrings_strWantSprint, "iSyncSprintState");
    atexit_atonexit(atexit_FixedStrings_strWantSprint);
}
}   // namespace ns_init_FixedStrings_strWantSprint

// @f4 0x1429b1dd0  shared/misc/GlobalFunc.cpp:1663
namespace ns_init_FixedStrings_strWardStrengthC {
class BSFixedString;

extern BSFixedString FixedStrings_strWardStrengthC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWardStrengthC();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWardStrengthC()
{
    BSFixedString_ctor_char(&FixedStrings_strWardStrengthC, "fCastStrength");
    atexit_atonexit(atexit_FixedStrings_strWardStrengthC);
}
}   // namespace ns_init_FixedStrings_strWardStrengthC

// @f4 0x1429b1e00  shared/misc/GlobalFunc.cpp:1582
namespace ns_init_FixedStrings_strWeapBackBone {
class BSFixedString;

extern BSFixedString FixedStrings_strWeapBackBone;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWeapBackBone();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWeapBackBone()
{
    BSFixedString_ctor_char(&FixedStrings_strWeapBackBone, "WeaponBack");
    atexit_atonexit(atexit_FixedStrings_strWeapBackBone);
}
}   // namespace ns_init_FixedStrings_strWeapBackBone

// @f4 0x1429b1e30  shared/misc/GlobalFunc.cpp:1575
namespace ns_init_FixedStrings_strWeapon {
class BSFixedString;

extern BSFixedString FixedStrings_strWeapon;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWeapon();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWeapon()
{
    BSFixedString_ctor_char(&FixedStrings_strWeapon, "Weapon");
    atexit_atonexit(atexit_FixedStrings_strWeapon);
}
}   // namespace ns_init_FixedStrings_strWeapon

// @f4 0x1429b1e60  shared/misc/GlobalFunc.cpp:1640
namespace ns_init_FixedStrings_strWeaponAdjust {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponAdjust;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWeaponAdjust();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWeaponAdjust()
{
    BSFixedString_ctor_char(&FixedStrings_strWeaponAdjust, "weapAdj");
    atexit_atonexit(atexit_FixedStrings_strWeaponAdjust);
}
}   // namespace ns_init_FixedStrings_strWeaponAdjust

// @f4 0x1429b1e90  shared/misc/GlobalFunc.cpp:1720
namespace ns_init_FixedStrings_strWeaponCharge {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponCharge;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWeaponCharge();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWeaponCharge()
{
    BSFixedString_ctor_char(&FixedStrings_strWeaponCharge, "iWeaponCharge");
    atexit_atonexit(atexit_FixedStrings_strWeaponCharge);
}
}   // namespace ns_init_FixedStrings_strWeaponCharge

// @f4 0x1429b1ec0  shared/misc/GlobalFunc.cpp:1730
namespace ns_init_FixedStrings_strWeaponDrawnSyncState {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponDrawnSyncState;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWeaponDrawnSyncState();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWeaponDrawnSyncState()
{
    BSFixedString_ctor_char(&FixedStrings_strWeaponDrawnSyncState, "iSyncWeaponDrawState");
    atexit_atonexit(atexit_FixedStrings_strWeaponDrawnSyncState);
}
}   // namespace ns_init_FixedStrings_strWeaponDrawnSyncState

// @f4 0x1429b1ef0  shared/misc/GlobalFunc.cpp:1735
namespace ns_init_FixedStrings_strWeaponFire {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponFire;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWeaponFire();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWeaponFire()
{
    BSFixedString_ctor_char(&FixedStrings_strWeaponFire, "WeaponFire");
    atexit_atonexit(atexit_FixedStrings_strWeaponFire);
}
}   // namespace ns_init_FixedStrings_strWeaponFire

// @f4 0x1429b1f20  shared/misc/GlobalFunc.cpp:1576
namespace ns_init_FixedStrings_strWeaponLeft {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponLeft;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWeaponLeft();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWeaponLeft()
{
    BSFixedString_ctor_char(&FixedStrings_strWeaponLeft, "WeaponLeft");
    atexit_atonexit(atexit_FixedStrings_strWeaponLeft);
}
}   // namespace ns_init_FixedStrings_strWeaponLeft

// @f4 0x1429b1f50  shared/misc/GlobalFunc.cpp:1671
namespace ns_init_FixedStrings_strWeaponLeftSwing {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponLeftSwing;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWeaponLeftSwing();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWeaponLeftSwing()
{
    BSFixedString_ctor_char(&FixedStrings_strWeaponLeftSwing, "weaponLeftSwing");
    atexit_atonexit(atexit_FixedStrings_strWeaponLeftSwing);
}
}   // namespace ns_init_FixedStrings_strWeaponLeftSwing

// @f4 0x1429b1f80  shared/misc/GlobalFunc.cpp:1721
namespace ns_init_FixedStrings_strWeaponPower {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponPower;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWeaponPower();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWeaponPower()
{
    BSFixedString_ctor_char(&FixedStrings_strWeaponPower, "fWeaponPower");
    atexit_atonexit(atexit_FixedStrings_strWeaponPower);
}
}   // namespace ns_init_FixedStrings_strWeaponPower

// @f4 0x1429b1fb0  shared/misc/GlobalFunc.cpp:1641
namespace ns_init_FixedStrings_strWeaponSpeed {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponSpeed;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWeaponSpeed();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWeaponSpeed()
{
    BSFixedString_ctor_char(&FixedStrings_strWeaponSpeed, "weaponSpeedMult");
    atexit_atonexit(atexit_FixedStrings_strWeaponSpeed);
}
}   // namespace ns_init_FixedStrings_strWeaponSpeed

// @f4 0x1429b1fe0  shared/misc/GlobalFunc.cpp:1670
namespace ns_init_FixedStrings_strWeaponSwing {
class BSFixedString;

extern BSFixedString FixedStrings_strWeaponSwing;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWeaponSwing();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWeaponSwing()
{
    BSFixedString_ctor_char(&FixedStrings_strWeaponSwing, "weaponSwing");
    atexit_atonexit(atexit_FixedStrings_strWeaponSwing);
}
}   // namespace ns_init_FixedStrings_strWeaponSwing

// @f4 0x1429b2010  shared/misc/GlobalFunc.cpp:1760
namespace ns_init_FixedStrings_strWorkshopPowerInputString {
class BSFixedString;

extern BSFixedString FixedStrings_strWorkshopPowerInputString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWorkshopPowerInputString();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWorkshopPowerInputString()
{
    BSFixedString_ctor_char(&FixedStrings_strWorkshopPowerInputString, "P-WS-Input");
    atexit_atonexit(atexit_FixedStrings_strWorkshopPowerInputString);
}
}   // namespace ns_init_FixedStrings_strWorkshopPowerInputString

// @f4 0x1429b2040  shared/misc/GlobalFunc.cpp:1761
namespace ns_init_FixedStrings_strWorkshopPowerOutputString {
class BSFixedString;

extern BSFixedString FixedStrings_strWorkshopPowerOutputString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWorkshopPowerOutputString();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWorkshopPowerOutputString()
{
    BSFixedString_ctor_char(&FixedStrings_strWorkshopPowerOutputString, "P-WS-Output");
    atexit_atonexit(atexit_FixedStrings_strWorkshopPowerOutputString);
}
}   // namespace ns_init_FixedStrings_strWorkshopPowerOutputString

// @f4 0x1429b2070  shared/misc/GlobalFunc.cpp:1759
namespace ns_init_FixedStrings_strWorkshopSnapPointString {
class BSFixedString;

extern BSFixedString FixedStrings_strWorkshopSnapPointString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_strWorkshopSnapPointString();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_strWorkshopSnapPointString()
{
    BSFixedString_ctor_char(&FixedStrings_strWorkshopSnapPointString, "P-WS-Snap");
    atexit_atonexit(atexit_FixedStrings_strWorkshopSnapPointString);
}
}   // namespace ns_init_FixedStrings_strWorkshopSnapPointString

// @f4 0x1429b20a0  shared/misc/GlobalFunc.cpp:1627
namespace ns_init_FixedStrings_striIsPlayer {
class BSFixedString;

extern BSFixedString FixedStrings_striIsPlayer;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_FixedStrings_striIsPlayer();
extern int atexit_atonexit(void (*cleanup)());

void init_FixedStrings_striIsPlayer()
{
    BSFixedString_ctor_char(&FixedStrings_striIsPlayer, "iIsPlayer");
    atexit_atonexit(atexit_FixedStrings_striIsPlayer);
}
}   // namespace ns_init_FixedStrings_striIsPlayer

// @f4 0x1429b20d0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_GlobalFunc {
extern "C" float fBS2HkScaleSC_GlobalFunc;
extern "C" float vBS2HkScaleSC_GlobalFunc;
extern "C" float vBS2HkScaleSC_m128_f32_1_GlobalFunc;
extern "C" float vBS2HkScaleSC_m128_f32_2_GlobalFunc;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_GlobalFunc()
{
    float v = fBS2HkScaleSC_GlobalFunc;
    vBS2HkScaleSC_GlobalFunc = v;
    vBS2HkScaleSC_m128_f32_1_GlobalFunc = v;
    vBS2HkScaleSC_m128_f32_2_GlobalFunc = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_GlobalFunc

// @f4 0x1429b2100  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_GlobalFunc {
extern "C" float fHk2BSScaleSC_GlobalFunc;
extern "C" float vHk2BSScaleSC_GlobalFunc;
extern "C" float vHk2BSScaleSC_m128_f32_1_GlobalFunc;
extern "C" float vHk2BSScaleSC_m128_f32_2_GlobalFunc;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_GlobalFunc()
{
    float v = fHk2BSScaleSC_GlobalFunc;
    vHk2BSScaleSC_GlobalFunc = v;
    vHk2BSScaleSC_m128_f32_1_GlobalFunc = v;
    vHk2BSScaleSC_m128_f32_2_GlobalFunc = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_GlobalFunc

// @f4 0x142b59c00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GlobalFunc {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GlobalFunc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GlobalFunc

// @f4 0x142b59c10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GlobalFunc {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GlobalFunc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GlobalFunc

// @f4 0x142b59c20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GlobalFunc {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GlobalFunc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GlobalFunc

// @f4 0x142b59c30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GlobalFunc {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GlobalFunc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GlobalFunc

// @f4 0x142b59c40
namespace ns_atexit_FixedStrings_ActorMobilityNotFullyCrippled {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_ActorMobilityNotFullyCrippled;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_ActorMobilityNotFullyCrippled() { BSFixedString_dtor(&FixedStrings_ActorMobilityNotFullyCrippled); }
}   // namespace ns_atexit_FixedStrings_ActorMobilityNotFullyCrippled

// @f4 0x142b59c50
namespace ns_atexit_FixedStrings_strActorResponse {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strActorResponse;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strActorResponse() { BSFixedString_dtor(&FixedStrings_strActorResponse); }
}   // namespace ns_atexit_FixedStrings_strActorResponse

// @f4 0x142b59c60
namespace ns_atexit_FixedStrings_strAimCrippleWobble {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimCrippleWobble;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAimCrippleWobble() { BSFixedString_dtor(&FixedStrings_strAimCrippleWobble); }
}   // namespace ns_atexit_FixedStrings_strAimCrippleWobble

// @f4 0x142b59c70
namespace ns_atexit_FixedStrings_strAimHeadingCurrent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimHeadingCurrent;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAimHeadingCurrent() { BSFixedString_dtor(&FixedStrings_strAimHeadingCurrent); }
}   // namespace ns_atexit_FixedStrings_strAimHeadingCurrent

// @f4 0x142b59c80
namespace ns_atexit_FixedStrings_strAimHeadingMaxLeft {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimHeadingMaxLeft;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAimHeadingMaxLeft() { BSFixedString_dtor(&FixedStrings_strAimHeadingMaxLeft); }
}   // namespace ns_atexit_FixedStrings_strAimHeadingMaxLeft

// @f4 0x142b59c90
namespace ns_atexit_FixedStrings_strAimHeadingMaxRight {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimHeadingMaxRight;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAimHeadingMaxRight() { BSFixedString_dtor(&FixedStrings_strAimHeadingMaxRight); }
}   // namespace ns_atexit_FixedStrings_strAimHeadingMaxRight

// @f4 0x142b59ca0
namespace ns_atexit_FixedStrings_strAimLookingCurrent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimLookingCurrent;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAimLookingCurrent() { BSFixedString_dtor(&FixedStrings_strAimLookingCurrent); }
}   // namespace ns_atexit_FixedStrings_strAimLookingCurrent

// @f4 0x142b59cb0
namespace ns_atexit_FixedStrings_strAimLookingMaxDown {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimLookingMaxDown;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAimLookingMaxDown() { BSFixedString_dtor(&FixedStrings_strAimLookingMaxDown); }
}   // namespace ns_atexit_FixedStrings_strAimLookingMaxDown

// @f4 0x142b59cc0
namespace ns_atexit_FixedStrings_strAimLookingMaxUp {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimLookingMaxUp;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAimLookingMaxUp() { BSFixedString_dtor(&FixedStrings_strAimLookingMaxUp); }
}   // namespace ns_atexit_FixedStrings_strAimLookingMaxUp

// @f4 0x142b59cd0
namespace ns_atexit_FixedStrings_strAimSightsName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimSightsName;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAimSightsName() { BSFixedString_dtor(&FixedStrings_strAimSightsName); }
}   // namespace ns_atexit_FixedStrings_strAimSightsName

// @f4 0x142b59ce0
namespace ns_atexit_FixedStrings_strAimWobble {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimWobble;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAimWobble() { BSFixedString_dtor(&FixedStrings_strAimWobble); }
}   // namespace ns_atexit_FixedStrings_strAimWobble

// @f4 0x142b59cf0
namespace ns_atexit_FixedStrings_strAimWobbleSpeedMult {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAimWobbleSpeedMult;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAimWobbleSpeedMult() { BSFixedString_dtor(&FixedStrings_strAimWobbleSpeedMult); }
}   // namespace ns_atexit_FixedStrings_strAimWobbleSpeedMult

// @f4 0x142b59d00
namespace ns_atexit_FixedStrings_strAllowRotation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAllowRotation;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAllowRotation() { BSFixedString_dtor(&FixedStrings_strAllowRotation); }
}   // namespace ns_atexit_FixedStrings_strAllowRotation

// @f4 0x142b59d10
namespace ns_atexit_FixedStrings_strAmmoMultiple {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAmmoMultiple;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAmmoMultiple() { BSFixedString_dtor(&FixedStrings_strAmmoMultiple); }
}   // namespace ns_atexit_FixedStrings_strAmmoMultiple

// @f4 0x142b59d20
namespace ns_atexit_FixedStrings_strAmmoSingle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAmmoSingle;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAmmoSingle() { BSFixedString_dtor(&FixedStrings_strAmmoSingle); }
}   // namespace ns_atexit_FixedStrings_strAmmoSingle

// @f4 0x142b59d30
namespace ns_atexit_FixedStrings_strAnimObjDraw {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAnimObjDraw;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAnimObjDraw() { BSFixedString_dtor(&FixedStrings_strAnimObjDraw); }
}   // namespace ns_atexit_FixedStrings_strAnimObjDraw

// @f4 0x142b59d40
namespace ns_atexit_FixedStrings_strAnimObjLoad {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAnimObjLoad;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAnimObjLoad() { BSFixedString_dtor(&FixedStrings_strAnimObjLoad); }
}   // namespace ns_atexit_FixedStrings_strAnimObjLoad

// @f4 0x142b59d50
namespace ns_atexit_FixedStrings_strAnimVariableScaleName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAnimVariableScaleName;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAnimVariableScaleName() { BSFixedString_dtor(&FixedStrings_strAnimVariableScaleName); }
}   // namespace ns_atexit_FixedStrings_strAnimVariableScaleName

// @f4 0x142b59d60
namespace ns_atexit_FixedStrings_strAnimationDriven {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAnimationDriven;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAnimationDriven() { BSFixedString_dtor(&FixedStrings_strAnimationDriven); }
}   // namespace ns_atexit_FixedStrings_strAnimationDriven

// @f4 0x142b59d70
namespace ns_atexit_FixedStrings_strArmorModBodyPartPropName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strArmorModBodyPartPropName;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strArmorModBodyPartPropName() { BSFixedString_dtor(&FixedStrings_strArmorModBodyPartPropName); }
}   // namespace ns_atexit_FixedStrings_strArmorModBodyPartPropName

// @f4 0x142b59d80
namespace ns_atexit_FixedStrings_strArrow0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strArrow0;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strArrow0() { BSFixedString_dtor(&FixedStrings_strArrow0); }
}   // namespace ns_atexit_FixedStrings_strArrow0

// @f4 0x142b59d90
namespace ns_atexit_FixedStrings_strArrow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strArrow;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strArrow() { BSFixedString_dtor(&FixedStrings_strArrow); }
}   // namespace ns_atexit_FixedStrings_strArrow

// @f4 0x142b59da0
namespace ns_atexit_FixedStrings_strArrowQuiver {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strArrowQuiver;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strArrowQuiver() { BSFixedString_dtor(&FixedStrings_strArrowQuiver); }
}   // namespace ns_atexit_FixedStrings_strArrowQuiver

// @f4 0x142b59db0
namespace ns_atexit_FixedStrings_strArrowRelease {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strArrowRelease;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strArrowRelease() { BSFixedString_dtor(&FixedStrings_strArrowRelease); }
}   // namespace ns_atexit_FixedStrings_strArrowRelease

// @f4 0x142b59dc0
namespace ns_atexit_FixedStrings_strAttachLight {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAttachLight;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAttachLight() { BSFixedString_dtor(&FixedStrings_strAttachLight); }
}   // namespace ns_atexit_FixedStrings_strAttachLight

// @f4 0x142b59dd0
namespace ns_atexit_FixedStrings_strAttachLightOverride {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAttachLightOverride;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAttachLightOverride() { BSFixedString_dtor(&FixedStrings_strAttachLightOverride); }
}   // namespace ns_atexit_FixedStrings_strAttachLightOverride

// @f4 0x142b59de0
namespace ns_atexit_FixedStrings_strAttachSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAttachSound;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAttachSound() { BSFixedString_dtor(&FixedStrings_strAttachSound); }
}   // namespace ns_atexit_FixedStrings_strAttachSound

// @f4 0x142b59df0
namespace ns_atexit_FixedStrings_strAttackStopEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAttackStopEvent;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAttackStopEvent() { BSFixedString_dtor(&FixedStrings_strAttackStopEvent); }
}   // namespace ns_atexit_FixedStrings_strAttackStopEvent

// @f4 0x142b59e00
namespace ns_atexit_FixedStrings_strAttackWinEnd {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAttackWinEnd;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAttackWinEnd() { BSFixedString_dtor(&FixedStrings_strAttackWinEnd); }
}   // namespace ns_atexit_FixedStrings_strAttackWinEnd

// @f4 0x142b59e10
namespace ns_atexit_FixedStrings_strAttackWinStart {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAttackWinStart;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAttackWinStart() { BSFixedString_dtor(&FixedStrings_strAttackWinStart); }
}   // namespace ns_atexit_FixedStrings_strAttackWinStart

// @f4 0x142b59e20
namespace ns_atexit_FixedStrings_strAxeBone {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strAxeBone;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strAxeBone() { BSFixedString_dtor(&FixedStrings_strAxeBone); }
}   // namespace ns_atexit_FixedStrings_strAxeBone

// @f4 0x142b59e30
namespace ns_atexit_FixedStrings_strBackpack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBackpack;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strBackpack() { BSFixedString_dtor(&FixedStrings_strBackpack); }
}   // namespace ns_atexit_FixedStrings_strBackpack

// @f4 0x142b59e40
namespace ns_atexit_FixedStrings_strBip01Spine2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBip01Spine2;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strBip01Spine2() { BSFixedString_dtor(&FixedStrings_strBip01Spine2); }
}   // namespace ns_atexit_FixedStrings_strBip01Spine2

// @f4 0x142b59e50
namespace ns_atexit_FixedStrings_strBip01Spine {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBip01Spine;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strBip01Spine() { BSFixedString_dtor(&FixedStrings_strBip01Spine); }
}   // namespace ns_atexit_FixedStrings_strBip01Spine

// @f4 0x142b59e60
namespace ns_atexit_FixedStrings_strBlastRadiusNode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBlastRadiusNode;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strBlastRadiusNode() { BSFixedString_dtor(&FixedStrings_strBlastRadiusNode); }
}   // namespace ns_atexit_FixedStrings_strBlastRadiusNode

// @f4 0x142b59e70
namespace ns_atexit_FixedStrings_strBodyMorphOffset {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBodyMorphOffset;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strBodyMorphOffset() { BSFixedString_dtor(&FixedStrings_strBodyMorphOffset); }
}   // namespace ns_atexit_FixedStrings_strBodyMorphOffset

// @f4 0x142b59e80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBowBone;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strBowBone() { BSFixedString_dtor(&FixedStrings_strBowBone); }

// @f4 0x142b59e90
namespace ns_atexit_FixedStrings_strBowZoom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strBowZoom;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strBowZoom() { BSFixedString_dtor(&FixedStrings_strBowZoom); }
}   // namespace ns_atexit_FixedStrings_strBowZoom

// @f4 0x142b59ea0
namespace ns_atexit_FixedStrings_strCameraControlNode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strCameraControlNode;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strCameraControlNode() { BSFixedString_dtor(&FixedStrings_strCameraControlNode); }
}   // namespace ns_atexit_FixedStrings_strCameraControlNode

// @f4 0x142b59eb0
namespace ns_atexit_FixedStrings_strCloseString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strCloseString;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strCloseString() { BSFixedString_dtor(&FixedStrings_strCloseString); }
}   // namespace ns_atexit_FixedStrings_strCloseString

// @f4 0x142b59ec0
namespace ns_atexit_FixedStrings_strConstraintOffset {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strConstraintOffset;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strConstraintOffset() { BSFixedString_dtor(&FixedStrings_strConstraintOffset); }
}   // namespace ns_atexit_FixedStrings_strConstraintOffset

// @f4 0x142b59ed0
namespace ns_atexit_FixedStrings_strCrashLand {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strCrashLand;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strCrashLand() { BSFixedString_dtor(&FixedStrings_strCrashLand); }
}   // namespace ns_atexit_FixedStrings_strCrashLand

// @f4 0x142b59ee0
namespace ns_atexit_FixedStrings_strCullBoneEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strCullBoneEvent;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strCullBoneEvent() { BSFixedString_dtor(&FixedStrings_strCullBoneEvent); }
}   // namespace ns_atexit_FixedStrings_strCullBoneEvent

// @f4 0x142b59ef0
namespace ns_atexit_FixedStrings_strDVPG {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FixedStrings_strDVPG;
void BSFixedString_dtor(void *object);

void atexit_FixedStrings_strDVPG() { BSFixedString_dtor(&FixedStrings_strDVPG); }
}   // namespace ns_atexit_FixedStrings_strDVPG
