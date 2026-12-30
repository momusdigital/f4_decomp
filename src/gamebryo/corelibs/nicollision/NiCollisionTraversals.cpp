// Functions of gamebryo/corelibs/nicollision/NiCollisionTraversals in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "BSIntrusiveRefCounted.h"
#include "NiTransform.h"
#include "NiPoint2.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "shared/NiTNewInterface.h"
#include "shared/NiBoundingVolume.h"
#include "fields/NiAVObject.h"
#include "types/NiCollisionObject.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiSwitchNode.h"
#include "types/NiNode.h"
#include "enums/BSContainer.h"

// @f4 0x141bdc230  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:102
namespace ns_NiCollisionTraversals_IFindIntersections_ctor {
extern void* NiCollisionTraversals_IFindIntersections_vftable[];

void** NiCollisionTraversals_IFindIntersections_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = NiCollisionTraversals_IFindIntersections_vftable;
	return apThis;
}
}   // namespace ns_NiCollisionTraversals_IFindIntersections_ctor

// @f4 0x141bdc250  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:106
namespace ns_NiCollisionTraversals_IFindIntersections_dtor {
// The destructor of NiCollisionTraversals::IFindIntersections: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace NiCollisionTraversals {
// src: RTTI
class IFindIntersections {
public:
    virtual ~IFindIntersections();
};
}

NiCollisionTraversals::IFindIntersections::~IFindIntersections()
{
}
}   // namespace ns_NiCollisionTraversals_IFindIntersections_dtor

// @f4 0x141bdc270  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:111
namespace ns_NiCollisionTraversals_InstallSpecializedIntersection {
extern "C" void* NiCollisionTraversals_gInstalledIntersectionTests;
extern "C" uint32_t NiCollisionTraversals_gInstalledIntersectionTests_at_10;
extern "C" void BSTArray_Add_NiCollisionTraversals(void* self, void* ptr);

extern "C" void NiCollisionTraversals_InstallSpecializedIntersection(void* arPtr)
{
    void* r9 = *static_cast<void**>(arPtr);
    if (r9 == nullptr) {
        return;
    }
    uint32_t r10d = NiCollisionTraversals_gInstalledIntersectionTests_at_10;
    uint32_t eax = 0xFFFFFFFF;
    uint32_t edx = 0;
    if (r10d != 0) {
        void** r8 = static_cast<void**>(NiCollisionTraversals_gInstalledIntersectionTests);
        do {
            if (eax != 0xFFFFFFFF) {
                break;
            }
            if (*r8 == r9) {
                eax = edx;
            }
            ++edx;
            r8 += 1;
        } while (edx < r10d);
        if (eax != 0xFFFFFFFF) {
            return;
        }
    }
    BSTArray_Add_NiCollisionTraversals(&NiCollisionTraversals_gInstalledIntersectionTests, arPtr);
}
}   // namespace ns_NiCollisionTraversals_InstallSpecializedIntersection

// @f4 0x141bdc2d0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:119
namespace ns_NiCollisionTraversals_UninstallSpecializedIntersection {
struct ReferencePointerArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
};
extern ReferencePointerArray NiCollisionTraversals_gInstalledIntersectionTests;
extern void BSTArray_RemoveFast_NiCollisionTraversals(ReferencePointerArray *array, uint32_t first,
                          uint32_t count);

// src: reasoned removal of the first matching pointer from a global array.
void RemoveRegisteredReference(void *const *arPtr) {
  void *value = *arPtr;
  if (value) {
    uint32_t count = NiCollisionTraversals_gInstalledIntersectionTests.elements.size;
    uint32_t found = static_cast<uint32_t>(-1);
    uint32_t index = 0;
    if (count) {
      void **entry = static_cast<void **>(NiCollisionTraversals_gInstalledIntersectionTests.allocator.data);
      do {
        if (found != static_cast<uint32_t>(-1))
          break;
        if (*entry == value)
          found = index;
        ++index;
        ++entry;
      } while (index < count);
      if (found != static_cast<uint32_t>(-1))
        BSTArray_RemoveFast_NiCollisionTraversals(&NiCollisionTraversals_gInstalledIntersectionTests, found, 1);
    }
  }
}
}   // namespace ns_NiCollisionTraversals_UninstallSpecializedIntersection

// @f4 0x141bdc330  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:172
namespace ns_NiCollisionTraversals_CreateCollisionData {
// Does nothing (an empty override or callback).
void NiCollisionTraversals_CreateCollisionData()
{
}
}   // namespace ns_NiCollisionTraversals_CreateCollisionData

// @f4 0x141bdc340  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:137
namespace ns_NiCollisionTraversals_CheckForCollisionData {
class NiNode;


class NiNode : public NiAVObject {
public:
    uint8_t pad_120[0x08];
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};

// src: PC_PDB_2019 0x141bdc340
namespace NiCollisionTraversals {
bool CheckForCollisionData(NiAVObject* pkRoot, bool bRecursive) {
    if (pkRoot->m_spCollisionObject) {
        return true;
    }
    if (!bRecursive) {
        return false;
    }
    if (pkRoot->IsNode()) {
        NiNode* pkNode = static_cast<NiNode*>(pkRoot);
        uint32_t uiCount = pkNode->m_usSize;
        for (uint32_t i = 0; i < uiCount; ++i) {
            NiAVObject* pkChild = pkNode->m_pBase[i];
            if (pkChild && CheckForCollisionData(pkChild, bRecursive)) {
                return true;
            }
        }
    }
    return false;
}
}
}   // namespace ns_NiCollisionTraversals_CheckForCollisionData

// @f4 0x141bdc3f0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:177
namespace ns_NiCollisionTraversals_ClearWorldVelocities {
class NiCollisionObject
{
public:
    char pad[0x18];
    NiPoint3 kWorldVelocity;     // +0x18
    NiPoint3 kPrevWorldVelocity; // +0x24
};

class NiNode;

class NiAVObject
{
public:
    virtual void V0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void V3();
    virtual NiNode* IsNode();
    char pad08[0xf8];
    NiCollisionObject* m_spCollisionObject; // +0x100
    char pad108[0x18];
};

class NiNode : public NiAVObject
{
public:
    void* m_childrenVtbl;     // +0x120
    NiAVObject** m_pBase;     // +0x128
    unsigned short m_usMaxSize; // +0x130
    unsigned short m_usSize;    // +0x132
    unsigned short GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int i) const { return m_pBase[i]; }
};

namespace NiCollisionTraversals
{
    void ClearWorldVelocities(NiAVObject* pkRoot, NiPoint3& kValue);
}

void NiCollisionTraversals::ClearWorldVelocities(NiAVObject* pkRoot, NiPoint3& kValue)
{
    NiCollisionObject* pkCollision = pkRoot->m_spCollisionObject;
    if (pkCollision)
    {
        pkCollision->kWorldVelocity = kValue;
        pkCollision->kPrevWorldVelocity = kValue;
    }
    if (pkRoot->IsNode())
    {
        NiNode* pkNode = (NiNode*)pkRoot;
        unsigned int uiCount = pkNode->GetArrayCount();
        for (unsigned int i = 0; i < uiCount; i++)
        {
            NiAVObject* pkChild = pkNode->GetAt(i);
            if (pkChild)
                ClearWorldVelocities(pkChild, kValue);
        }
    }
}
}   // namespace ns_NiCollisionTraversals_ClearWorldVelocities

// @f4 0x141bdc4a0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:206
namespace ns_NiCollisionTraversals_CreateWorldVertices {
// src: reasoned name — recursive cleanup of a polymorphic tree node
struct Node;

extern "C" {
    void   MemoryManager_UpdateInitState(void* a, void* b);
    void*  MemoryManager_Allocate(void* a, unsigned int b, unsigned int c, unsigned int d);
    void*  NiCollisionData_ctor_NiAVObject(void* a, void* b);
    void   NiCollisionData_CreateWorldVertices(void* a);
}

extern int           MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

struct Node {
    virtual void vf0() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void vf3() = 0;
    virtual void* vf4() = 0;   // vtable +0x20
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void* IsGeometry() = 0;   // vtable +0x40

    char   pad1[0x100 - 8];
    void*  field_100;
    char   pad2[0x20];
    Node** arr;
    char   pad3[2];
    uint16_t count;
};

void NiCollisionTraversals_CreateWorldVertices(Node* pkObj)
{
    if (!pkObj)
        return;

    Node*  p = pkObj;
    void*  f = p->field_100;
    unsigned int i = 0;

    if (f) {
        NiCollisionData_CreateWorldVertices(f);
    } else {
        void* v = p->IsGeometry();
        if (v) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* p2 = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, 0);
            NiCollisionData_CreateWorldVertices(p2 ? NiCollisionData_ctor_NiAVObject(p2, p) : nullptr);
        }
    }

    void* q = p->vf4();
    if (q) {
        if (i < p->count) {
            do {
                Node* e = p->arr[i];
                if (e)
                    NiCollisionTraversals_CreateWorldVertices(e);
                ++i;
            } while (i < p->count);
        }
    }
}
}   // namespace ns_NiCollisionTraversals_CreateWorldVertices

// @f4 0x141bdc580  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:246
namespace ns_NiCollisionTraversals_UpdateWorldVertices {
struct Node;
void NiCollisionData_UpdateWorldVertices(void* p);
void NiCollisionTraversals_UpdateWorldVertices(Node* obj);

struct Node
{
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual Node* AsNode();

    char pad[0x100 - 8];
    void* extra;
    char pad2[0x128 - 0x108];
    Node** children;
    char pad3[0x132 - 0x130];
    uint16_t count;
};

void NiCollisionTraversals_UpdateWorldVertices(Node* pkObj)
{
    if (!pkObj)
        return;
    if (pkObj->extra)
        NiCollisionData_UpdateWorldVertices(pkObj->extra);
    if (pkObj->AsNode())
    {
        for (uint32_t i = 0; i < pkObj->count; ++i)
        {
            Node* c = pkObj->children[i];
            if (c)
                NiCollisionTraversals_UpdateWorldVertices(c);
        }
    }
}
}   // namespace ns_NiCollisionTraversals_UpdateWorldVertices

// @f4 0x141bdc600  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:271
namespace ns_NiCollisionTraversals_DestroyWorldVertices {
// src: FNV bhkRigidBody traversal; target direct property operation.
struct Property{void NiCollisionData_DestroyWorldVertices();};
struct Scene{virtual void slot0();virtual void DeleteThis();virtual void GetRTTI();virtual void slot3();virtual Scene* AsNode();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;Property* property;void* field108;void* field110;void* field118;void* field120;Scene** children;unsigned short capacity,count;};
void NiCollisionTraversals_DestroyWorldVertices(Scene* pkObj){if(!pkObj)return;if(pkObj->property)pkObj->property->NiCollisionData_DestroyWorldVertices();if(pkObj->AsNode()){for(unsigned i=0;i<pkObj->count;++i)if(pkObj->children[i])NiCollisionTraversals_DestroyWorldVertices(pkObj->children[i]);}}
}   // namespace ns_NiCollisionTraversals_DestroyWorldVertices

// @f4 0x141bdc760  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:337
namespace ns_NiCollisionTraversals_UpdateWorldNormals {
struct Property{void NiCollisionData_UpdateWorldNormals();};struct Object{virtual void slot0();virtual void DeleteThis();virtual void GetRTTI();virtual void slot3();virtual void* AsNode();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;Property* property;void* field108;void* field110;void* field118;void* field120;Object** children;unsigned short capacity,count;};void NiCollisionTraversals_UpdateWorldNormals(Object* pkObj){if(!pkObj)return;if(pkObj->property)pkObj->property->NiCollisionData_UpdateWorldNormals();if(pkObj->AsNode()){for(unsigned i=0;i<pkObj->count;++i){Object* child=pkObj->children[i];if(child)NiCollisionTraversals_UpdateWorldNormals(child);}}}
}   // namespace ns_NiCollisionTraversals_UpdateWorldNormals

// @f4 0x141bdc7e0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:362
namespace ns_NiCollisionTraversals_DestroyWorldNormals {
// src: FNV bhkRigidBody traversal; target direct property operation.
struct Property{void NiCollisionData_DestroyWorldNormals();};
struct Scene{virtual void slot0();virtual void DeleteThis();virtual void GetRTTI();virtual void slot3();virtual Scene* AsNode();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;Property* property;void* field108;void* field110;void* field118;void* field120;Scene** children;unsigned short capacity,count;};
void NiCollisionTraversals_DestroyWorldNormals(Scene* pkObj){if(!pkObj)return;if(pkObj->property)pkObj->property->NiCollisionData_DestroyWorldNormals();if(pkObj->AsNode()){for(unsigned i=0;i<pkObj->count;++i)if(pkObj->children[i])NiCollisionTraversals_DestroyWorldNormals(pkObj->children[i]);}}
}   // namespace ns_NiCollisionTraversals_DestroyWorldNormals

// @f4 0x141bdc860  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1240
namespace ns_NiCollisionTraversals_UpdateWorldData {
struct Params {
    float f;
    uint8_t pad4[0x4];
    uint64_t a;
    uint64_t b;
    uint32_t c;
};

struct Target {
    void* vt;
    uint8_t pad8[0xf8];
    void* helper;
    uint8_t pad108[0x20];
    Target** items;
    uint8_t pad130[0x2];
    uint16_t count;
};

void NiCollisionTraversals_UpdateWorldData(Target* pkRoot)
{
    if (!pkRoot)
        return;
    void* hp = pkRoot->helper;
    uint32_t i = 0;
    if (hp) {
        Params UpdateData;
        UpdateData.f = 0.0f;
        UpdateData.a = 0;
        UpdateData.b = 0;
        UpdateData.c = 0;
        typedef void (*Fn)(void*, Params*);
        (*(Fn*)(*(uint8_t**)hp + 0x148))(hp, &UpdateData);
    }
    typedef void* (*Fn2)(void*);
    void* r = (*(Fn2*)(*(uint8_t**)pkRoot + 0x20))(pkRoot);
    if (r) {
        for (; i < pkRoot->count; i++) {
            Target* item = pkRoot->items[i];
            if (item)
                NiCollisionTraversals_UpdateWorldData(item);
        }
    }
}
}   // namespace ns_NiCollisionTraversals_UpdateWorldData

// @f4 0x141bdcb60  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:685
namespace ns_NiCollisionTraversals_TestPropagateCollisions {
// src: Gamebryo 2.6 NiCollisionTraversals.cpp:796 TestPropagateCollisions (FO4 variant per disasm)

class NiAVObject;
class NiNode;
class NiCollisionData;

class NiCollisionData
{
public:
	enum PropagationMode
	{
		PROPAGATE_ON_SUCCESS,
		PROPAGATE_ON_FAILURE,
		PROPAGATE_ALWAYS,
		PROPAGATE_NEVER
	};
	enum CollisionMode
	{
		USE_OBB = 0,
		USE_TRI = 1,
		USE_ABV = 2,
		NOTEST = 3
	};

	PropagationMode GetPropagationMode() const { return m_ePropagationMode; }
	CollisionMode GetCollisionMode() const { return m_eCollisionMode; }

	unsigned char unk_0000[0x30];
	PropagationMode m_ePropagationMode;   // 0x30
	CollisionMode m_eCollisionMode;       // 0x34
};

class NiAVObject
{
public:
	virtual ~NiAVObject();
	virtual void unk_v01();
	virtual void unk_v02();
	virtual void unk_v03();
	virtual NiAVObject* GetNode();

	unsigned char unk_0008[0x100 - 0x08];
	NiCollisionData* m_pkCollisionData;   // 0x100
};

inline NiCollisionData* NiGetCollisionData(NiAVObject* pkObj)
{
	return pkObj->m_pkCollisionData;
}

class NiNode : public NiAVObject
{
public:
	unsigned int GetArrayCount() const { return m_uiChildrenCount; }
	NiAVObject* GetAt(unsigned int uiIdx) const { return m_pChildren[uiIdx]; }

	unsigned char unk_0108[0x128 - 0x108];
	NiAVObject** m_pChildren;             // 0x128
	unsigned short m_kChildren_m_usMaxSize;
	unsigned short m_uiChildrenCount;     // 0x132
};

namespace NiCollisionGroup
{
	const int CONTINUE_COLLISIONS = 0;
	const int TERMINATE_COLLISIONS = 1;

	class Record
	{
	public:
		bool m_bLocked;                   // 0x00
		enum IntersectCacheMode
		{
			NO_INTERSECT = 0,
			INTERSECT,
			NEED_TEST
		};
		IntersectCacheMode m_eIntersectCache;   // 0x04

		Record(NiAVObject* pkRoot, NiAVObject* pkObject, int iMaxDepth, int iBinSize)
		{
			m_pkRoot = pkRoot;
			m_pkObject = pkObject;
			m_iMaxDepth = iMaxDepth;
			m_iBinSize = iBinSize;
			m_bLocked = false;
			m_eIntersectCache = NEED_TEST;
		}
		NiAVObject* GetRoot() { return m_pkRoot; }
		NiAVObject* GetAVObject() { return m_pkObject; }
		int GetMaxDepth() { return m_iMaxDepth; }
		int GetBinSize() { return m_iBinSize; }

		NiAVObject* m_pkRoot;             // 0x08
		NiAVObject* m_pkObject;           // 0x10
		int m_iMaxDepth;                  // 0x18
		int m_iBinSize;                   // 0x1c
	};
}

namespace NiCollisionTraversals
{
	int TestCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess);
	int TestCollisionsForRecord0(NiNode* pkNode, float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess);
	int TestCollisionsForRecord1(NiNode* pkNode, float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess);
	int TestPropagateCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess);

	__forceinline bool ShouldPropagationOccur(NiCollisionData::PropagationMode ePropagation, bool bCollisionSuccess)
	{
		switch (ePropagation)
		{
		case NiCollisionData::PROPAGATE_ALWAYS:
			return true;
		case NiCollisionData::PROPAGATE_ON_SUCCESS:
			if (bCollisionSuccess)
				return true;
			break;
		case NiCollisionData::PROPAGATE_ON_FAILURE:
			if (!bCollisionSuccess)
				return true;
			break;
		default:
			break;
		}
		return false;
	}
}

// src: Gamebryo 2.6 NiCollisionTraversals.cpp:796
int NiCollisionTraversals::TestPropagateCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess)
{
	if (!kRecord0.m_bLocked)
	{
		NiAVObject* pkObj1 = kRecord0.GetAVObject();
		NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);

		if (pkCD1)
		{
			if ((pkCD1->GetPropagationMode() == NiCollisionData::PROPAGATE_ON_SUCCESS && bCollisionSuccess) ||
				(pkCD1->GetPropagationMode() == NiCollisionData::PROPAGATE_ON_FAILURE && !bCollisionSuccess))
			{
				NiNode* pkNode = (NiNode*)pkObj1;
				unsigned int uiTotalCnt = pkNode->GetArrayCount();

				for (unsigned int uiCnt = 0; uiCnt < uiTotalCnt; uiCnt++)
				{
					NiAVObject* pkChild = pkNode->GetAt(uiCnt);
					if (pkChild == 0)
						continue;

					NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(), pkChild, kRecord0.GetMaxDepth(), kRecord0.GetBinSize());
					if (TestCollisions(fDeltaTime, kNewRecord0, kRecord1, bCollisionSuccess) == NiCollisionGroup::TERMINATE_COLLISIONS)
					{
						return NiCollisionGroup::TERMINATE_COLLISIONS;
					}
				}
				return NiCollisionGroup::CONTINUE_COLLISIONS;
			}
		}

		kRecord0.m_bLocked = true;
		if (TestPropagateCollisions(fDeltaTime, kRecord0, kRecord1, bCollisionSuccess) == NiCollisionGroup::TERMINATE_COLLISIONS)
		{
			kRecord0.m_bLocked = false;
			return NiCollisionGroup::TERMINATE_COLLISIONS;
		}
		kRecord0.m_bLocked = false;
	}

	if (!kRecord0.m_bLocked)
	{
		bool bPropagate;
		NiAVObject* pkObj1 = kRecord0.GetAVObject();
		if (!pkObj1 || !pkObj1->GetNode())
		{
			return NiCollisionGroup::CONTINUE_COLLISIONS;
		}

		NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);
		if (pkCD1)
		{
			NiCollisionData::PropagationMode ePropagation1 = pkCD1->GetPropagationMode();
			if (pkCD1->GetCollisionMode() == NiCollisionData::NOTEST)
			{
				if (ePropagation1 != NiCollisionData::PROPAGATE_ALWAYS)
				{
					return NiCollisionGroup::CONTINUE_COLLISIONS;
				}
				else
				{
					bPropagate = true;
				}
			}
			else
			{
				bPropagate = ShouldPropagationOccur(ePropagation1, bCollisionSuccess);
			}
		}
		else
		{
			bPropagate = true;
		}

		if (bPropagate)
		{
			return TestCollisionsForRecord0((NiNode*)pkObj1, fDeltaTime, kRecord0, kRecord1, bCollisionSuccess);
		}
	}
	else
	{
		bool bPropagate;
		NiAVObject* pkObj2 = kRecord1.GetAVObject();
		NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);
		if (pkCD2)
		{
			NiCollisionData::PropagationMode ePropagation2 = pkCD2->GetPropagationMode();
			if (pkCD2->GetCollisionMode() == NiCollisionData::NOTEST)
			{
				if (ePropagation2 != NiCollisionData::PROPAGATE_ALWAYS)
				{
					return NiCollisionGroup::CONTINUE_COLLISIONS;
				}
				else
				{
					bPropagate = true;
				}
			}
			else
			{
				bPropagate = ShouldPropagationOccur(ePropagation2, bCollisionSuccess);
			}
		}
		else
		{
			bPropagate = true;
		}

		if (bPropagate)
		{
			return TestCollisionsForRecord1((NiNode*)pkObj2, fDeltaTime, kRecord0, kRecord1, bCollisionSuccess);
		}
	}

	return NiCollisionGroup::CONTINUE_COLLISIONS;
}
}   // namespace ns_NiCollisionTraversals_TestPropagateCollisions

// @f4 0x141bdcda0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:388
namespace ns_NiCollisionTraversals_TestCollisions {
struct Shape
{
    char pad00[0x34];
    int type;                   // 0x34
};

struct NiAVObject
{
    char pad00[0x100];
    Shape* m_spCollisionObject;     // 0x100
};

struct Record
{
    char pad00[0x10];
    NiAVObject* body;       // 0x10
};

void NiCollisionTraversals_TestPropagateCollisions(float t, Record* a, Record* b, bool* out);
int NiCollisionTraversals_TestHandleCollisions(Shape* shape, Record* a, Record* b, bool* out);
void NiCollisionTraversals_TestCollisionDataAndCollisions(float t, Record* a, Record* b, bool* out);

bool NiCollisionTraversals_TestCollisions(float fDeltaTime, Record* a, Record* kRecord1)
{
    bool result = false;
    Shape* shapeA = a->body->m_spCollisionObject;
    Shape* shapeB = kRecord1->body->m_spCollisionObject;
    if (shapeA && shapeB)
    {
        int typeA = shapeA->type;
        int typeB = shapeB->type;
        result = false;
        if (typeA == 3 || typeB == 3)
        {
            result = true;
        }
        else if (NiCollisionTraversals_TestHandleCollisions(shapeB, a, kRecord1, &result) == 1)
        {
            return result;
        }
        NiCollisionTraversals_TestPropagateCollisions(fDeltaTime, a, kRecord1, &result);
    }
    else
    {
        NiCollisionTraversals_TestCollisionDataAndCollisions(fDeltaTime, a, kRecord1, &result);
    }
    return result;
}
}   // namespace ns_NiCollisionTraversals_TestCollisions

// @f4 0x141bdce80  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:404
namespace ns_NiCollisionTraversals_TestCollisions_bool {
struct Object;
struct NiAVObject;
struct Node;
struct Item;
struct Record;
struct Element;

struct Object
{
    uint8_t unknown000[0x10];
    NiAVObject* unknown010;
};

struct NiAVObject
{
    uint8_t unknown000[0x100];
    Record* m_spCollisionObject;
};

struct Node
{
    uint8_t unknown000[0x10];
    Item* unknown010;
};

struct Item
{
    uint8_t unknown000[0x100];
    Element* unknown100;
};

struct Record
{
    uint8_t unknown000[0x34];
    int unknown034;
};

struct Element
{
    uint8_t unknown000[0x34];
    int unknown034;
};

int NiCollisionTraversals_TestPropagateCollisions(float, Object*, Node*, uint8_t*);  // NiCollisionTraversals::TestPropagateCollisions (src: PDB 1.10.155)
int NiCollisionTraversals_TestHandleCollisions(float, Object*, Node*, uint8_t*);  // NiCollisionTraversals::TestHandleCollisions (src: PDB 1.10.155)
int NiCollisionTraversals_TestCollisionDataAndCollisions(float, Object*, Node*, uint8_t*);  // NiCollisionTraversals::TestCollisionDataAndCollisions (src: PDB 1.10.155)

namespace NiCollisionTraversals {
    int TestCollisions(float, Object*, Node*, uint8_t*);
}

// src: PDB 1.10.155 (function name, parameter names)
int NiCollisionTraversals::TestCollisions(float fDeltaTime, Object* kRecord0, Node* kRecord1, uint8_t* bCollision)
{
    int value;
    Record* record;
    Element* element;
    int count;

    record = kRecord0->unknown010->m_spCollisionObject;
    element = kRecord1->unknown010->unknown100;
    if (record == 0 || element == 0)
    {
        count = NiCollisionTraversals_TestCollisionDataAndCollisions(fDeltaTime, kRecord0, kRecord1, bCollision);
    }
    else
    {
        count = record->unknown034;
        value = element->unknown034;
        *bCollision = 0;
        if (count == 3 || value == 3)
        {
            *bCollision = 1;
        }
        else
        {
            count = NiCollisionTraversals_TestHandleCollisions(fDeltaTime, kRecord0, kRecord1, bCollision);
            if (count == 1)
            {
                return 1;
            }
        }
        count = NiCollisionTraversals_TestPropagateCollisions(fDeltaTime, kRecord0, kRecord1, bCollision);
    }
    return count;
}
}   // namespace ns_NiCollisionTraversals_TestCollisions_bool

// @f4 0x141bdcf20  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:633
namespace ns_NiCollisionTraversals_TestCollisionsForRecord0 {
// src: PC_PDB_2019 0x141bdcf20 (Gamebryo/CoreLibs/NiCollision/NiCollisionTraversals.cpp)

class NiAVObject;

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> >, reduced)
class NiAVObjectArray
{
public:
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    unsigned int GetSize() const { return m_usSize; }

    void* pVtable;              // 00
    NiAVObject** m_pBase;       // 08
    unsigned short m_usMaxSize; // 10
    unsigned short m_usSize;    // 12
};

// src: PC_PDB_2019 (NiNode, reduced: the child array at +0x120)
class NiNode
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }

    char m_cAVObject[0x120];        // 000 NiAVObject
    NiAVObjectArray m_kChildren;    // 120
};

// src: PC_PDB_2019 (NiCollisionGroup)
class NiCollisionGroup
{
public:
    enum
    {
        CONTINUE_COLLISIONS = 0,
        TERMINATE_COLLISIONS = 1
    };

    class Record
    {
    public:
        enum IntersectCacheMode
        {
            INTERSECT_CACHE_0,
            INTERSECT_CACHE_1,
            INTERSECT_CACHE_INVALID
        };

        Record(NiAVObject* pkRoot, NiAVObject* pkObject, int iMaxDepth, int iBinSize)
            : m_pkRoot(pkRoot), m_pkObject(pkObject), m_iMaxDepth(iMaxDepth), m_iBinSize(iBinSize)
        {
            m_bLocked = false;
            m_eIntersectCache = INTERSECT_CACHE_INVALID;
        }

        NiAVObject* GetRoot() const { return m_pkRoot; }
        int GetMaxDepth() const { return m_iMaxDepth; }
        int GetBinSize() const { return m_iBinSize; }

        bool m_bLocked;                         // 00
        IntersectCacheMode m_eIntersectCache;   // 04
        NiAVObject* m_pkRoot;                   // 08
        NiAVObject* m_pkObject;                 // 10
        int m_iMaxDepth;                        // 18
        int m_iBinSize;                         // 1C
    };
};

namespace NiCollisionTraversals
{
    int TestCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess);

    int TestCollisionsForRecord0(NiNode* pkNode, float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess);
}

int NiCollisionTraversals::TestCollisionsForRecord0(NiNode* pkNode, float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess)
{
    const unsigned int uiSize = pkNode->GetArrayCount();
    for (unsigned int i = 0; i < uiSize; i++)
    {
        NiAVObject* pkChild = pkNode->GetAt(i);
        if (pkChild)
        {
            NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(), pkChild, kRecord0.GetMaxDepth(), kRecord0.GetBinSize());
            if (TestCollisions(fDeltaTime, kNewRecord0, kRecord1, bCollisionSuccess) == NiCollisionGroup::TERMINATE_COLLISIONS)
                return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
    }
    return NiCollisionGroup::CONTINUE_COLLISIONS;
}
}   // namespace ns_NiCollisionTraversals_TestCollisionsForRecord0

// @f4 0x141bdd000  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:659
namespace ns_NiCollisionTraversals_TestCollisionsForRecord1 {
class NiNode;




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

class NiCollisionGroup {
public:
    class Record {
    public:
        enum Propagation { ON_SUCCESS, ON_FAILURE, ALWAYS, NEVER };

        Record(NiAVObject* root, NiAVObject* object, int depth, int maxDepth)
            : m_pkRoot(root), m_pkObject(object), m_iDepth(depth), m_iMaxDepth(maxDepth)
        {
            m_bPropagated = false;
            m_ePropagation = ALWAYS;
        }

        bool m_bPropagated;
        Propagation m_ePropagation;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iDepth;
        int m_iMaxDepth;
    };
};

namespace NiCollisionTraversals {
int TestCollisions(float time, NiCollisionGroup::Record& record0, NiCollisionGroup::Record& record1, bool& collision);

// src: PC_PDB_2019 0x141bdd000
int TestCollisionsForRecord1(NiNode* pkNode, float fDeltaTime, NiCollisionGroup::Record& kRecord0,
                             NiCollisionGroup::Record& kRecord1, bool& bCollisionSuccess)
{
    const unsigned int count = pkNode->GetArrayCount();
    for (unsigned int index = 0; index < count; ++index) {
        NiAVObject* child = pkNode->GetAt(index);
        if (child) {
            NiCollisionGroup::Record kNewRecord1(kRecord1.m_pkRoot, child, kRecord1.m_iDepth, kRecord1.m_iMaxDepth);
            if (TestCollisions(fDeltaTime, kRecord0, kNewRecord1, bCollisionSuccess) == 1)
                return 1;
        }
    }
    return 0;
}
}
}   // namespace ns_NiCollisionTraversals_TestCollisionsForRecord1

// @f4 0x141bdd0e0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1053
namespace ns_NiCollisionTraversals_TestHandleCollisions {

class NiCollisionGroup {
public:
    class Record {
    public:
        enum Propagation { ON_SUCCESS, ON_FAILURE, ALWAYS, NEVER };

        bool m_bPropagated;
        Propagation m_ePropagation;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iDepth;
        int m_iMaxDepth;
    };
};

class NiCollisionData {
public:
    enum CollisionTest {
        OBB_VS_OBB,
        OBB_VS_TRI,
        OBB_VS_ABV,
        OBB_VS_NIBOUND,
        TRI_VS_TRI,
        TRI_VS_ABV,
        TRI_VS_NIBOUND,
        ABV_VS_ABV,
        ABV_VS_NIBOUND,
        NIBOUND_VS_NIBOUND
    };

    static CollisionTest GetCollisionTestType(NiAVObject* object0, NiAVObject* object1);
};

namespace NiCollisionUtils {
bool TriToBndVolTestIntersect(float time, NiAVObject* object0, NiAVObject* object1, bool& collision);
}

namespace NiCollisionTraversals {
int Test_NIBOUNDvsNIBOUND(float time, NiAVObject* object0, NiAVObject* object1, bool& collision);
bool Test_OBBvsOBB(float time, NiAVObject* object0, NiAVObject* object1, NiCollisionGroup::Record& record0,
                   NiCollisionGroup::Record& record1);
bool Test_OBBvsTRI(float time, NiAVObject* object0, NiAVObject* object1, NiCollisionGroup::Record& record0,
                   NiCollisionGroup::Record& record1);
int Test_OBBvsABV(float time, NiAVObject* object0, NiAVObject* object1, NiCollisionGroup::Record& record0,
                  NiCollisionGroup::Record& record1, bool& collision);
int Test_TRIvsTRI(float time, NiAVObject* object0, NiAVObject* object1, bool& collision);
int Test_ABVvsABV(float time, NiAVObject* object0, NiAVObject* object1, bool& collision);

// src: PC_PDB_2019 0x141bdd0e0
int TestHandleCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
                         bool& bCollision)
{
    NiAVObject* object0 = kRecord0.m_pkObject;
    NiAVObject* object1 = kRecord1.m_pkObject;
    switch (NiCollisionData::GetCollisionTestType(object0, object1)) {
    case NiCollisionData::NIBOUND_VS_NIBOUND:
    case NiCollisionData::OBB_VS_NIBOUND:
    case NiCollisionData::ABV_VS_NIBOUND:
        return Test_NIBOUNDvsNIBOUND(fDeltaTime, object0, object1, bCollision);
    case NiCollisionData::OBB_VS_OBB:
        if (Test_OBBvsOBB(fDeltaTime, object0, object1, kRecord0, kRecord1))
            bCollision = true;
        return 1;
    case NiCollisionData::OBB_VS_TRI:
        if (Test_OBBvsTRI(fDeltaTime, object0, object1, kRecord0, kRecord1))
            bCollision = true;
        return 1;
    case NiCollisionData::OBB_VS_ABV:
        return Test_OBBvsABV(fDeltaTime, object0, object1, kRecord0, kRecord1, bCollision);
    case NiCollisionData::TRI_VS_TRI:
        return Test_TRIvsTRI(fDeltaTime, object0, object1, bCollision);
    case NiCollisionData::TRI_VS_ABV:
    case NiCollisionData::TRI_VS_NIBOUND:
        return NiCollisionUtils::TriToBndVolTestIntersect(fDeltaTime, object0, object1, bCollision);
    case NiCollisionData::ABV_VS_ABV:
        return Test_ABVvsABV(fDeltaTime, object0, object1, bCollision);
    default:
        return 0;
    }
}
}
}   // namespace ns_NiCollisionTraversals_TestHandleCollisions

// @f4 0x141bdd240  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:910
namespace ns_NiCollisionTraversals_PropagateCollisions {
// src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionTraversals.cpp:1016-1149
// src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionGroup.h:82-112, CoreLibs/NiCollision/NiCollisionData.h:77-97
// src: PC_PDB_2019 0x141bdd240 NiCollisionTraversals::PropagateCollisions

class NiAVObject;
class NiNode;
class NiCollisionObject;
class NiTimeController;
class NiOBBRoot;
class NiRTTI;


// src: PC_PDB_2019 NiTObjectArray<NiPointer<NiAVObject> > (NiTArray layout: m_pBase at +8, m_usSize at +18)
// src: Gamebryo 2.6 CoreLibs/NiMain/NiTArray.h, CoreLibs/NiMain/NiTArray.inl:43,135
template <class T>
class NiTObjectArray
{
public:
    unsigned int GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void* m_pad00;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};


// src: PC_PDB_2019 NiAVObject (0x120); m_spCollisionObject at 0x100
// src: Gamebryo 2.6 CoreLibs/NiMain/NiAVObject.h:136,275, CoreLibs/NiMain/NiAVObject.inl:325-328
class NiAVObject : public NiObjectNET
{
public:
    NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }

    NiNode* m_pkParent;                           // 0x28
    unsigned char pad_0030[0x100 - 0x30];
    NiPointer<NiCollisionObject> m_spCollisionObject;  // 0x100
    unsigned char pad_0108[0x120 - 0x108];
};

// src: PC_PDB_2019 NiNode (0x140); m_kChildren at 0x120
// src: Gamebryo 2.6 CoreLibs/NiMain/NiNode.inl:40-63 (the FO4 GetAt has no bounds check: the matched
// FindCollisionsForRecord0 at 0x141bdd5a0 loops straight from the count to the child load)
class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int uiIndex) const
    {
        return m_kChildren.GetAt(uiIndex);
    }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 0x120
    unsigned char pad_0138[0x140 - 0x138];
};

class NiCollisionObject : public NiObject
{
public:
    NiAVObject* m_pkSceneObject;  // 0x10
};

// src: PC_PDB_2019 NiCollisionData (0x78); field offsets from the PDB layout
// src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionData.inl (GetPropagationMode, GetCollisionMode)
// The FO4 CollisionMode values differ from Gamebryo 2.6: the constructor at
// 0x141be0e50 stores 3 in m_eCollisionMode (NOTEST) and 2 in m_ePropagationMode.
class NiCollisionData : public NiCollisionObject
{
public:
    enum PropagationMode
    {
        PROPAGATE_ON_SUCCESS,
        PROPAGATE_ON_FAILURE,
        PROPAGATE_ALWAYS,
        PROPAGATE_NEVER,
        PROPAGATIONMODE_POS
    };

    enum CollisionMode
    {
        USE_OBB = 0,
        USE_TRI = 1,
        USE_ABV = 2,
        NOTEST = 3,
        USE_NIBOUND = 4
    };

    PropagationMode GetPropagationMode() const { return m_ePropagationMode; }
    CollisionMode GetCollisionMode() const { return m_eCollisionMode; }

    NiPoint3 m_kLocalVelocity;        // 0x18
    NiPoint3 m_kWorldVelocity;        // 0x24
    PropagationMode m_ePropagationMode;  // 0x30
    CollisionMode m_eCollisionMode;      // 0x34
    NiBoundingVolume* m_pkModelABV;      // 0x38
    NiBoundingVolume* m_pkWorldABV;      // 0x40
    NiOBBRoot* m_pkOBBRoot;              // 0x48
    void* m_pfnCollideCallback;          // 0x50
    void* m_pvCollideCallbackData;       // 0x58
    NiPoint3* m_pkWorldVertex;           // 0x60
    NiPoint3* m_pkWorldNormal;           // 0x68
    bool m_bWorldVerticesNeedUpdate;     // 0x70
    bool m_bWorldNormalsNeedUpdate;      // 0x71
    unsigned short m_usNumVertices;      // 0x72
    unsigned short m_usNumTriangles;     // 0x74
    bool m_bAuxCallbacks;                // 0x76
};

// src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionData.h:29-30 (written as an inline function)
inline NiCollisionData* NiGetCollisionData(NiAVObject* pkNode) { return (NiCollisionData*)(pkNode->GetCollisionObject()); }

class NiCollisionGroup
{
public:
    enum { CONTINUE_COLLISIONS, TERMINATE_COLLISIONS, BREAKOUT_COLLISIONS };

    // src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionGroup.h:82-112
    class Record
    {
    public:
        enum IntersectCacheMode { NO_INTERSECT = 0, INTERSECT, NEED_TEST };

        Record(NiAVObject* pkRoot, NiAVObject* pkObject, int iMaxDepth,
            int iBinSize)
        {
            m_pkRoot = pkRoot;
            m_pkObject = pkObject;
            m_iMaxDepth = iMaxDepth;
            m_iBinSize = iBinSize;
            m_bLocked = false;
            m_eIntersectCache = NEED_TEST;
        }

        NiAVObject* GetRoot() { return m_pkRoot; }
        NiAVObject* GetAVObject() { return m_pkObject; }
        int GetMaxDepth() { return m_iMaxDepth; }
        int GetBinSize() { return m_iBinSize; }

        bool m_bLocked;                  // 0x00
        IntersectCacheMode m_eIntersectCache;  // 0x04

    protected:
        NiAVObject* m_pkRoot;            // 0x08
        NiAVObject* m_pkObject;          // 0x10
        int m_iMaxDepth;                 // 0x18
        int m_iBinSize;                  // 0x1c
    };
};

namespace NiCollisionTraversals
{

int FindCollisions(float fDeltaTime,
    NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1);

int FindCollisionsForRecord0(NiNode* pkNode, float fDeltaTime,
    NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1);

int FindCollisionsForRecord1(NiNode* pkNode, float fDeltaTime,
    NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1);

// src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionTraversals.cpp:944-964
inline bool ShouldPropagationOccur(NiCollisionData::PropagationMode ePropagation,
    bool bCollisionSuccess)
{
    switch (ePropagation)
    {
        case NiCollisionData::PROPAGATE_ALWAYS:
            return true;
        case NiCollisionData::PROPAGATE_ON_SUCCESS:
            if (bCollisionSuccess)
                return true;
            break;
        case NiCollisionData::PROPAGATE_ON_FAILURE:
            if (!bCollisionSuccess)
                return true;
            break;
        default:
            break;
    }

    return false;
}

// src: Gamebryo 2.6 CoreLibs/NiCollision/NiCollisionTraversals.cpp:1016-1149
int PropagateCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1, bool bCollisionSuccess)
{
    if (!kRecord0.m_bLocked)
    {
        NiAVObject* pkObj1 = kRecord0.GetAVObject();
        NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);

        if (pkCD1)
        {
            // Essentially we never lock down conditionals, but instead pass
            // along to their immediate children.
            if ((pkCD1->GetPropagationMode() == NiCollisionData::
                PROPAGATE_ON_SUCCESS && bCollisionSuccess) ||
                (pkCD1->GetPropagationMode() == NiCollisionData::
                PROPAGATE_ON_FAILURE && !bCollisionSuccess))
            {
                NiNode* pkNode = (NiNode*)pkObj1;
                unsigned int uiTotalCnt = pkNode->GetArrayCount();

                // Propagate to children.
                for (unsigned int uiCnt = 0; uiCnt < uiTotalCnt; uiCnt++)
                {
                    NiAVObject* pkChild = pkNode->GetAt(uiCnt);

                    if (pkChild == NULL)
                        continue;

                    NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(),
                        pkChild, kRecord0.GetMaxDepth(),
                        kRecord0.GetBinSize());

                    if (FindCollisions(fDeltaTime, kNewRecord0, kRecord1) ==
                        NiCollisionGroup::TERMINATE_COLLISIONS)
                    {
                        return NiCollisionGroup::TERMINATE_COLLISIONS;
                    }
                }

                return NiCollisionGroup::CONTINUE_COLLISIONS;
            }
        }

        // Begin the lock down.
        kRecord0.m_bLocked = true;
        if (PropagateCollisions(fDeltaTime, kRecord0, kRecord1,
            bCollisionSuccess) == NiCollisionGroup::TERMINATE_COLLISIONS)
        {
            kRecord0.m_bLocked = false;
            return NiCollisionGroup::TERMINATE_COLLISIONS;
        }
        kRecord0.m_bLocked = false;
    }

    if (!kRecord0.m_bLocked)
    {
        NiAVObject* pkObj1 = kRecord0.GetAVObject();
        if (!pkObj1 || !pkObj1->IsNode())
            return NiCollisionGroup::CONTINUE_COLLISIONS;

        bool bPropagate;

        NiCollisionData* pkCD1 = NiGetCollisionData(pkObj1);

        if (pkCD1)
        {
            NiCollisionData::PropagationMode ePropagation1 =
                pkCD1->GetPropagationMode();

            if (pkCD1->GetCollisionMode() == NiCollisionData::NOTEST)
            {
                if (ePropagation1 != NiCollisionData::PROPAGATE_ALWAYS)
                {
                    // Short circuit this case because NOTEST without
                    // propagation will not do anything.
                    return NiCollisionGroup::CONTINUE_COLLISIONS;
                }
                else bPropagate = true;
            }
            else
            {
                bPropagate = ShouldPropagationOccur(ePropagation1,
                    bCollisionSuccess);
            }
        }
        else bPropagate = true;

        if (bPropagate)
            return FindCollisionsForRecord0((NiNode*)pkObj1, fDeltaTime,
                kRecord0, kRecord1);
    }
    else
    {
        NiAVObject* pkObj2 = kRecord1.GetAVObject();

        bool bPropagate;

        NiCollisionData* pkCD2 = NiGetCollisionData(pkObj2);

        if (pkCD2)
        {
            NiCollisionData::PropagationMode ePropagation2 =
                pkCD2->GetPropagationMode();

            if (!pkObj2 || !pkObj2->IsNode())
                bPropagate = false;
            else if (pkCD2->GetCollisionMode() == NiCollisionData::NOTEST)
            {
                if (ePropagation2 != NiCollisionData::PROPAGATE_ALWAYS)
                {
                    // Short circuit this case because NOTEST without
                    // propagation will not do anything.
                    return NiCollisionGroup::CONTINUE_COLLISIONS;
                }
                else bPropagate = true;
            }
            else
            {
                bPropagate = ShouldPropagationOccur(ePropagation2,
                    bCollisionSuccess);
            }
        }
        else bPropagate = true;

        if (bPropagate)
            return FindCollisionsForRecord1((NiNode*)pkObj2, fDeltaTime,
                kRecord0, kRecord1);
    }

    return NiCollisionGroup::CONTINUE_COLLISIONS;  // Didn't need propagation.
}

}
}   // namespace ns_NiCollisionTraversals_PropagateCollisions

// @f4 0x141bdd440  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1177
namespace ns_NiCollisionTraversals_FindCollisions {
// src: PC_PDB_2019 0x141bdd440

extern const NiPoint3 NiPoint3_ZERO;
class NiCollisionData { public: char collisionState[0x34]; int mode; };
class NiAVObject { public: char sceneState[0x100]; NiCollisionData* collision; };
class NiCollisionGroup {
public:
    class Record {
    public:
        bool locked;
        int cacheMode;
        NiAVObject* root;
        NiAVObject* object;
        int maxDepth, binSize;
    };
    class Intersect {
    public:
        NiAVObject* root0;
        NiAVObject* root1;
        NiAVObject* object0;
        NiAVObject* object1;
        float time;
        NiPoint3 point, normal0, normal1;
        void* triangle0;
        void* triangle1;
        Intersect() : root0(0),root1(0),object0(0),object1(0),
            point(NiPoint3_ZERO),normal0(NiPoint3_ZERO),normal1(NiPoint3_ZERO),triangle0(0),triangle1(0) { time = 0.0f; }
    };
};
namespace NiCollisionTraversals {
typedef NiCollisionGroup::Record Record;
int FindCollisionDataAndCollisions(float,Record&,Record&);
int PropagateCollisions(float,Record&,Record&,bool);
int HandleCollisions(float,Record&,Record&,NiCollisionGroup::Intersect&,bool&);
int FindCollisions(float fDeltaTime,Record& kRecord0,Record& kRecord1) {
    NiCollisionData* first = kRecord0.object->collision;
    NiCollisionData* second = kRecord1.object->collision;
    if (!first || !second) return FindCollisionDataAndCollisions(fDeltaTime,kRecord0,kRecord1);
    int mode0 = first->mode;
    int mode1 = second->mode;
    bool bCollision = false;
    if (mode0 == 3 || mode1 == 3) {
        bCollision = true;
    } else {
        NiCollisionGroup::Intersect kIntr;
        int result = HandleCollisions(fDeltaTime,kRecord0,kRecord1,kIntr,bCollision);
        if (result == 1) return result;
    }
    return PropagateCollisions(fDeltaTime,kRecord0,kRecord1,bCollision);
}
}
}   // namespace ns_NiCollisionTraversals_FindCollisions

// @f4 0x141bdd5a0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:860
namespace ns_NiCollisionTraversals_FindCollisionsForRecord0 {

struct NiPointer
{
    NiAVObject* m_pObject;
};

struct NiTObjectArray
{
    void* pad00;
    NiPointer* ppObjects;
    uint16_t uMaxSize;
    uint16_t uSize;
    uint16_t uElementSize;
    uint8_t pad16[10];
};

class NiNode
{
public:
    uint8_t pad00[0x120];
    NiTObjectArray m_kChildren;
    uint8_t pad138[0x38];
};

namespace NiCollisionGroup
{
    class Record
    {
    public:
        bool m_bLocked;
        uint8_t pad01[3];
        int m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
}

namespace NiCollisionTraversals
{
    int FindCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1);
    int FindCollisionsForRecord0(NiNode* pkNode, float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1);
}

// src: PC_PDB_2019 0x141bdd5a0
int NiCollisionTraversals::FindCollisionsForRecord0(NiNode* pkNode, float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1)
{
    uint32_t count = pkNode->m_kChildren.uSize;
    uint32_t index = 0;
    if (count != 0)
    {
        size_t offset = 0;
        do
        {
            NiAVObject* pkChild = *(NiAVObject**)((uint8_t*)pkNode->m_kChildren.ppObjects + offset);
            if (pkChild != nullptr)
            {
                NiCollisionGroup::Record kNewRecord0;
                kNewRecord0.m_pkObject = pkChild;
                kNewRecord0.m_bLocked = false;
                kNewRecord0.m_eIntersectCache = 2;
                kNewRecord0.m_pkRoot = kRecord0.m_pkRoot;
                kNewRecord0.m_iMaxDepth = kRecord0.m_iMaxDepth;
                kNewRecord0.m_iBinSize = kRecord0.m_iBinSize;

                if (FindCollisions(fDeltaTime, kNewRecord0, kRecord1) == 1)
                {
                    return 1;
                }
            }
            ++index;
            offset += 8;
        } while (index < count);
    }
    return 0;
}
}   // namespace ns_NiCollisionTraversals_FindCollisionsForRecord0

// @f4 0x141bdd670  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:885
namespace ns_NiCollisionTraversals_FindCollisionsForRecord1 {
// Gamebryo scene-graph and collision types used by the traversal helpers.
// src: PDB 1.10.155

template <class T>
struct NiPointer {
    T* m_pObject;
};

template <class T>
struct NiTArray {
    void* vftable;
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

struct NiNode {
    void* vftable;        // NiRefObject
    uint8_t pad8[0x118];  // NiObjectNET / NiAVObject members
    NiTArray<NiPointer<NiAVObject>> m_kChildren;
};

struct NiCollisionGroup {
    struct Record {
        enum IntersectCacheMode {
            NO_INTERSECT = 0,
            NEED_TEST = 2,
        };

        bool m_bLocked;
        IntersectCacheMode m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
};

// NiCollisionTraversals::FindCollisions // src: PDB 1.10.155
int NiCollisionTraversals_FindCollisions(float fDeltaTime, NiCollisionGroup::Record* kRecord0,
                  NiCollisionGroup::Record* kRecord1);

// Scans the node's children: builds a record for each child and asks whether
// its subtree collides with kRecord0. Returns 1 on the first collision found.
// src: PDB 1.10.155
namespace NiCollisionTraversals {

int FindCollisionsForRecord1(NiNode* pkNode, float fDeltaTime,
                             NiCollisionGroup::Record* kRecord0,
                             NiCollisionGroup::Record* kRecord1)
{
    unsigned int usSize = pkNode->m_kChildren.m_usSize;
    for (unsigned int i = 0; i < usSize; ++i) {
        NiAVObject* pkChild = pkNode->m_kChildren.m_pBase[i].m_pObject;
        if (pkChild != nullptr) {
            NiCollisionGroup::Record kNewRecord1;
            kNewRecord1.m_pkRoot = kRecord1->m_pkRoot;
            kNewRecord1.m_iMaxDepth = kRecord1->m_iMaxDepth;
            kNewRecord1.m_iBinSize = kRecord1->m_iBinSize;
            kNewRecord1.m_pkObject = pkChild;
            kNewRecord1.m_bLocked = false;
            kNewRecord1.m_eIntersectCache = NiCollisionGroup::Record::NEED_TEST;
            if (NiCollisionTraversals_FindCollisions(fDeltaTime, kRecord0, &kNewRecord1) == 1)
                return 1;
        }
    }
    return 0;
}

} // namespace NiCollisionTraversals
}   // namespace ns_NiCollisionTraversals_FindCollisionsForRecord1

// @f4 0x141bdd740  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:543
namespace ns_NiCollisionTraversals_FindCollisionDataAndCollisions {
// src: PC_PDB_2019 0x141bdd740 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
class NiNode;
class NiCollisionObject;

// src: PDB 1.10.155 (members, GetBaseRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// NiSwitchNode::ms_RTTI (src: PDB 1.10.155), a static member the shared map does not name
extern const NiRTTI NiSwitchNode_ms_RTTI;


// src: PDB 1.10.155 (virtual slots 0 to 4, members, GetCollisionObject): only the collision object is used here
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    // the compiler orders overloaded virtual functions in reverse: the const IsNode is slot 3, this one slot 4
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }

private:
    uint8_t unknown008[0xF8];
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint8_t unknown108[0x18];
};

// src: PDB 1.10.155 (members, GetSize, GetAt)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

private:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (base, members, GetArrayCount, GetAt)
class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }

private:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint8_t unknown138[0x8];
};

// src: PDB 1.10.155 (base, members, GetIndex)
class NiSwitchNode : public NiNode
{
public:
    int GetIndex() const { return m_iIndex; }

private:
    uint8_t unknown140[0x4];
    int m_iIndex;
};

// src: PDB 1.10.155 (nested class, members, the constructor and its parameters, the accessors, the enumerators with
// their literal values)
class NiCollisionGroup
{
public:
    class Record
    {
    public:
        enum IntersectCacheMode
        {
            NO_INTERSECT = 0,
            INTERSECT = 1,
            NEED_TEST = 2
        };

        Record(NiAVObject* pkRoot, NiAVObject* pkObject, int iMaxDepth, int iBinSize)
        {
            m_pkRoot = pkRoot;
            m_pkObject = pkObject;
            m_iMaxDepth = iMaxDepth;
            m_iBinSize = iBinSize;
            m_bLocked = false;
            m_eIntersectCache = NEED_TEST;
        }

        NiAVObject* GetRoot() { return m_pkRoot; }
        NiAVObject* GetAVObject() { return m_pkObject; }
        int GetMaxDepth() { return m_iMaxDepth; }
        int GetBinSize() { return m_iBinSize; }

    private:
        bool m_bLocked;
        IntersectCacheMode m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
};

namespace NiCollisionTraversals
{
    int FindCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1);

    // Whether a node in the pair stands in for its children: the first record's node without collision data of its
    // own is searched child by child against the second (a switch node only through its active child), otherwise the
    // second record's node the same way against the first. 1 stops the search, 0 lets it go on.
    int FindCollisionDataAndCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
                                       NiCollisionGroup::Record& kRecord1)
    {
        NiAVObject* firstObject = kRecord0.GetAVObject();

        if (firstObject->GetCollisionObject() == 0 && firstObject->IsNode())
        {
            NiNode* node = static_cast<NiNode*>(firstObject);

            unsigned int start = 0;
            unsigned int end = node->GetArrayCount();

            for (const NiRTTI* rtti = firstObject->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
            {
                if (rtti == &NiSwitchNode_ms_RTTI)
                {
                    start = static_cast<NiSwitchNode*>(firstObject)->GetIndex();
                    end = start + 1;
                    break;
                }
            }

            for (unsigned int i = start; i < end; i++)
            {
                NiAVObject* child = node->GetAt(i);
                if (child == 0)
                {
                    continue;
                }

                NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(), child, kRecord0.GetMaxDepth(),
                                                     kRecord0.GetBinSize());
                if (FindCollisions(fDeltaTime, kNewRecord0, kRecord1) == 1)
                {
                    return 1;
                }
            }

            return 0;
        }

        NiAVObject* secondObject = kRecord1.GetAVObject();

        if (secondObject->GetCollisionObject() == 0 && secondObject->IsNode())
        {
            NiNode* node = static_cast<NiNode*>(secondObject);

            unsigned int start = 0;
            unsigned int end = node->GetArrayCount();

            for (const NiRTTI* rtti = secondObject->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
            {
                if (rtti == &NiSwitchNode_ms_RTTI)
                {
                    start = static_cast<NiSwitchNode*>(secondObject)->GetIndex();
                    end = start + 1;
                    break;
                }
            }

            for (unsigned int i = start; i < end; i++)
            {
                NiAVObject* child = node->GetAt(i);
                if (child == 0)
                {
                    continue;
                }

                NiCollisionGroup::Record kNewRecord1(kRecord1.GetRoot(), child, kRecord1.GetMaxDepth(),
                                                     kRecord1.GetBinSize());
                if (FindCollisions(fDeltaTime, kRecord0, kNewRecord1) == 1)
                {
                    return 1;
                }
            }

            return 0;
        }

        return 0;
    }
}
}   // namespace ns_NiCollisionTraversals_FindCollisionDataAndCollisions

// @f4 0x141bdd930  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:455
namespace ns_NiCollisionTraversals_TestCollisionDataAndCollisions {
// src: PC_PDB_2019 0x141bdd930 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
class NiNode;
class NiCollisionObject;

// src: PDB 1.10.155 (members, GetBaseRTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// NiSwitchNode::ms_RTTI (src: PDB 1.10.155), a static member the shared map does not name
extern const NiRTTI NiSwitchNode_ms_RTTI;


// src: PDB 1.10.155 (virtual slots 0 to 4, members, GetCollisionObject): only the collision object is used here
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    // the compiler orders overloaded virtual functions in reverse: the const IsNode is slot 3, this one slot 4
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }

private:
    uint8_t unknown008[0xF8];
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint8_t unknown108[0x18];
};

// src: PDB 1.10.155 (members, GetSize, GetAt)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

private:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (base, members, GetArrayCount, GetAt)
class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.GetAt(uiIndex); }

private:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint8_t unknown138[0x8];
};

// src: PDB 1.10.155 (base, members, GetIndex)
class NiSwitchNode : public NiNode
{
public:
    int GetIndex() const { return m_iIndex; }

private:
    uint8_t unknown140[0x4];
    int m_iIndex;
};

// src: PDB 1.10.155 (nested class, members, the constructor and its parameters, the accessors, the enumerators with
// their literal values)
class NiCollisionGroup
{
public:
    class Record
    {
    public:
        enum IntersectCacheMode
        {
            NO_INTERSECT = 0,
            INTERSECT = 1,
            NEED_TEST = 2
        };

        Record(NiAVObject* pkRoot, NiAVObject* pkObject, int iMaxDepth, int iBinSize)
        {
            m_pkRoot = pkRoot;
            m_pkObject = pkObject;
            m_iMaxDepth = iMaxDepth;
            m_iBinSize = iBinSize;
            m_bLocked = false;
            m_eIntersectCache = NEED_TEST;
        }

        NiAVObject* GetRoot() { return m_pkRoot; }
        NiAVObject* GetAVObject() { return m_pkObject; }
        int GetMaxDepth() { return m_iMaxDepth; }
        int GetBinSize() { return m_iBinSize; }

    private:
        bool m_bLocked;
        IntersectCacheMode m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
};

namespace NiCollisionTraversals
{
    int TestCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
                       bool& bCollision);

    // Whether a node in the pair stands in for its children: the first record's node without collision data of its
    // own is tested child by child against the second (a switch node through the children up to its active one),
    // otherwise the second record's node the same way against the first; bCollision is set by the tests. 1 stops the
    // search, 0 lets it go on.
    int TestCollisionDataAndCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
                                       NiCollisionGroup::Record& kRecord1, bool& bCollision)
    {
        NiAVObject* firstObject = kRecord0.GetAVObject();

        if (firstObject->GetCollisionObject() == 0 && firstObject->IsNode())
        {
            NiNode* node = static_cast<NiNode*>(firstObject);

            unsigned int end = node->GetArrayCount();

            // a switch node: the children up to its active one
            for (const NiRTTI* rtti = firstObject->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
            {
                if (rtti == &NiSwitchNode_ms_RTTI)
                {
                    end = static_cast<NiSwitchNode*>(firstObject)->GetIndex() + 1;
                    break;
                }
            }

            for (unsigned int i = 0; i < end; i++)
            {
                NiAVObject* child = node->GetAt(i);
                if (child == 0)
                {
                    continue;
                }

                NiCollisionGroup::Record kNewRecord0(kRecord0.GetRoot(), child, kRecord0.GetMaxDepth(),
                                                     kRecord0.GetBinSize());
                if (TestCollisions(fDeltaTime, kNewRecord0, kRecord1, bCollision) == 1)
                {
                    return 1;
                }
            }

            return 0;
        }

        NiAVObject* secondObject = kRecord1.GetAVObject();

        if (secondObject->GetCollisionObject() == 0 && secondObject->IsNode())
        {
            NiNode* node = static_cast<NiNode*>(secondObject);

            unsigned int end = node->GetArrayCount();

            // a switch node: the children up to its active one
            for (const NiRTTI* rtti = secondObject->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
            {
                if (rtti == &NiSwitchNode_ms_RTTI)
                {
                    end = static_cast<NiSwitchNode*>(secondObject)->GetIndex() + 1;
                    break;
                }
            }

            for (unsigned int i = 0; i < end; i++)
            {
                NiAVObject* child = node->GetAt(i);
                if (child == 0)
                {
                    continue;
                }

                NiCollisionGroup::Record kNewRecord1(kRecord1.GetRoot(), child, kRecord1.GetMaxDepth(),
                                                     kRecord1.GetBinSize());
                if (TestCollisions(fDeltaTime, kRecord0, kNewRecord1, bCollision) == 1)
                {
                    return 1;
                }
            }

            return 0;
        }

        return 0;
    }
}
}   // namespace ns_NiCollisionTraversals_TestCollisionDataAndCollisions

// @f4 0x141bdde90  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1496
namespace ns_NiCollisionTraversals_Find_NIBOUNDvsNIBOUND {
struct Arg1;
struct Arg2;
struct Arg4;
struct Arg5;
struct Type4_100;
struct Type5_100;

struct Arg1
{
	char pad00[0x100];
	Type5_100* p100;
};

struct Arg2
{
	char pad00[0x100];
	Type4_100* p100;
};

struct Member20_Arg4
{
	char data[0x4];
};

struct Member24_Arg4
{
	char data[0xc];
};

struct Member30_Arg4
{
	char data[0xc];
};

struct Member3c_Arg4
{
	char data[0x8];
};

struct Arg4
{
	char pad00[0x20];
	Member20_Arg4 k20;
	Member24_Arg4 k24;
	Member30_Arg4 k30;
	Member3c_Arg4 k3c;
};

struct Arg5
{
	unsigned char u0;
};

struct Type4_100
{
	char pad00[0x30];
	unsigned int u30;
};

struct Type5_100
{
	char pad00[0x30];
	unsigned int u30;
};

unsigned char NiCollisionUtils_BoundingVolumeFindIntersect(void*, Arg1*, Arg2*, void*, void*, unsigned char, void*, void*);
unsigned int NiCollisionData_FindCollisionProcessing(Type5_100*, Arg4*, unsigned int, unsigned int);

unsigned int NiCollisionTraversals_Find_NIBOUNDvsNIBOUND(void*, Arg1* pkObj1, Arg2* pkObj2, bool bCalcNormals, Arg4* kIntr, Arg5* bCollision)
{
	Type5_100* p1002 = pkObj1->p100;
	Type4_100* p1003 = pkObj2->p100;
	unsigned char k3c2 = NiCollisionUtils_BoundingVolumeFindIntersect(&kIntr->k30, pkObj1, pkObj2, &kIntr->k20, &kIntr->k24, (unsigned char)((unsigned char)bCalcNormals), &kIntr->k30, &kIntr->k3c);
	if ((unsigned char)k3c2)
	{
	bCollision->u0 = 1;
	return NiCollisionData_FindCollisionProcessing(p1002, kIntr, p1002->u30, p1003->u30);

	}
	return 0;
}
}   // namespace ns_NiCollisionTraversals_Find_NIBOUNDvsNIBOUND

// @f4 0x141bddf30  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1523
namespace ns_NiCollisionTraversals_Find_OBBvsOBB {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class NiNode;
class NiAVObject;

class NiPoint3;
class NiCollisionData
{
public:
    void* GetWorldVertices() const { return m_pkWorldVertex; }

    void CreateWorldVertices();   // NiCollisionData::UpdateWorldVertices
    void UpdateWorldVertices();   // the second UpdateWorldVertices (named the same in the PDB)
    void CreateOBB(int iBinSize);
    int FindOBBCollisions(float fDeltaTime, NiCollisionData* pkTestData, NiAVObject* pkRoot1, NiAVObject* pkRoot2, NiAVObject* pkObj1, NiAVObject* pkObj2, int iMaxDepth1, int iMaxDepth2, bool& bCollision);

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
    NiPoint3* m_pkWorldVertex;
};

class NiAVObject
{
public:
    uint64_t m_data[32];
    NiCollisionData* m_spCollisionObject;
};

class NiCollisionGroup
{
public:
    class Record
    {
    public:
        NiAVObject* GetRoot() const { return m_pkRoot; }
        NiAVObject* GetAVObject() const { return m_pkObject; }
        int GetMaxDepth() const { return m_iMaxDepth; }
        int GetBinSize() const { return m_iBinSize; }

        bool m_bLocked;
        int m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
};

inline NiCollisionData* NiGetCollisionData(NiAVObject* pkObj)
{
    return pkObj->m_spCollisionObject;
}

namespace NiCollisionTraversals
{
    int Find_OBBvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollision);
}

// src: PC_PDB_2019 0x141bddf30
int NiCollisionTraversals::Find_OBBvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollision)
{
    NiCollisionData* pkData1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkData2 = NiGetCollisionData(pkObj2);

    if (!pkData1->GetWorldVertices())
        pkData1->CreateWorldVertices();
    if (!pkData2->GetWorldVertices())
        pkData2->CreateWorldVertices();
    pkData1->UpdateWorldVertices();
    pkData2->UpdateWorldVertices();

    pkData1->CreateOBB(kRecord0.GetBinSize());
    pkData2->CreateOBB(kRecord1.GetBinSize());

    return pkData1->FindOBBCollisions(fDeltaTime, pkData2, kRecord0.GetRoot(), kRecord1.GetRoot(), kRecord0.GetAVObject(), kRecord1.GetAVObject(), kRecord0.GetMaxDepth(), kRecord1.GetMaxDepth(), bCollision);
}
}   // namespace ns_NiCollisionTraversals_Find_OBBvsOBB

// @f4 0x141bde020  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1548
namespace ns_NiCollisionTraversals_Find_OBBvsTRI {
class NiNode;
class NiAVObject;

class NiPoint3;
class NiCollisionData
{
public:
    void* GetWorldVertices() const { return m_pkWorldVertex; }

    void NiCollisionData_CreateWorldVertices();   // NiCollisionData::UpdateWorldVertices
    void NiCollisionData_UpdateWorldVertices();   // the second UpdateWorldVertices (named the same in the PDB)
    void CreateOBB(int iBinSize);
    int FindOBBCollisions(float fDeltaTime, NiCollisionData* pkTestData, NiAVObject* pkRoot1, NiAVObject* pkRoot2, NiAVObject* pkObj1, NiAVObject* pkObj2, int iMaxDepth1, int iMaxDepth2, bool& bCollision);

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
    NiPoint3* m_pkWorldVertex;
};

class NiAVObject
{
public:
    uint64_t m_data[32];
    NiCollisionData* m_spCollisionObject;
};

class NiCollisionGroup
{
public:
    class Record
    {
    public:
        NiAVObject* GetRoot() const { return m_pkRoot; }
        NiAVObject* GetAVObject() const { return m_pkObject; }
        int GetMaxDepth() const { return m_iMaxDepth; }
        int GetBinSize() const { return m_iBinSize; }

        bool m_bLocked;
        int m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
};

inline NiCollisionData* NiGetCollisionData(NiAVObject* pkObj)
{
    return pkObj->m_spCollisionObject;
}

namespace NiCollisionTraversals
{
    int Find_OBBvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollision);
}

// src: PC_PDB_2019 0x141bde020
int NiCollisionTraversals::Find_OBBvsTRI(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1, bool& bCollision)
{
    NiCollisionData* pkData1 = NiGetCollisionData(pkObj1);
    NiCollisionData* pkData2 = NiGetCollisionData(pkObj2);

    if (!pkData1->GetWorldVertices())
        pkData1->NiCollisionData_CreateWorldVertices();
    if (!pkData2->GetWorldVertices())
        pkData2->NiCollisionData_CreateWorldVertices();
    pkData1->NiCollisionData_UpdateWorldVertices();
    pkData2->NiCollisionData_UpdateWorldVertices();

    pkData1->CreateOBB(kRecord0.GetBinSize());
    pkData2->CreateOBB(kRecord1.GetBinSize());

    return pkData1->FindOBBCollisions(fDeltaTime, pkData2, kRecord0.GetRoot(), kRecord1.GetRoot(), kRecord0.GetAVObject(), kRecord1.GetAVObject(), kRecord0.GetMaxDepth(), kRecord1.GetMaxDepth(), bCollision);
}
}   // namespace ns_NiCollisionTraversals_Find_OBBvsTRI

// @f4 0x141bde110  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1576
namespace ns_NiCollisionTraversals_Find_OBBvsABV {
// src: PC_PDB_2019 0x141bde110 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
class NiCollisionData;



// src: PDB 1.10.155 (members, GetCollisionObject): only the collision object is used here
class NiAVObject
{
public:
    NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }

private:
    uint8_t unknown000[0x100];
    NiPointer<NiCollisionObject> m_spCollisionObject;
};

// src: PDB 1.10.155 (nested classes, members, the accessors used here)
class NiCollisionGroup
{
public:
    class Intersect;

    class Record
    {
    public:
        NiAVObject* GetRoot() { return m_pkRoot; }
        NiAVObject* GetAVObject() { return m_pkObject; }
        int GetMaxDepth() { return m_iMaxDepth; }
        int GetBinSize() { return m_iBinSize; }

    private:
        bool m_bLocked;
        int m_eIntersectCache;
        NiAVObject* m_pkRoot;
        NiAVObject* m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
};

// src: PDB 1.10.155 (base, members, GetWorldVertices, CreateOBB, FindOBBCollisions and its parameters)
class NiCollisionData : public NiCollisionObject
{
public:
    const NiPoint3* GetWorldVertices() const { return m_pkWorldVertex; }

    void CreateOBB(int binSize);
    int FindOBBCollisions(float fDeltaTime, NiCollisionData* pkTestData, NiAVObject* pThisRoot, NiAVObject* pOtherRoot,
                          NiAVObject* pThisObj, NiAVObject* pOtherObj, int iMaxDepth, int iTestMaxDepth,
                          bool& bCollision);

private:
    uint8_t unknown018[0x48];
    NiPoint3* m_pkWorldVertex;
    NiPoint3* m_pkWorldNormal;
    uint8_t unknown070[0x8];
};

// NiCollisionData::UpdateWorldVertices (src: PDB 1.10.155), which the shared map does not name: the collision data's
// world vertices brought up to its object's transform
void NiCollisionData_UpdateWorldVertices(NiCollisionData* collisionData);

namespace NiCollisionUtils
{
    // src: PDB 1.10.155 (parameters)
    int TriToBndVolFindIntersect(float fTime, NiAVObject* pkTBG, NiAVObject* pkOther, bool bCalcNormals,
                                 NiCollisionGroup::Intersect& kIntr, bool& bCollision);
}

namespace NiCollisionTraversals
{
    // The contacts of pkObj1 and pkObj2: through their bounding-box trees, built just in time over their current world
    // vertices, when both have world vertices; otherwise through the triangles of the first against the bounding
    // volume of the second.
    int Find_OBBvsABV(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0,
                      NiCollisionGroup::Record& kRecord1, bool bNormals, NiCollisionGroup::Intersect& kIntr,
                      bool& bCollision)
    {
        NiCollisionData* firstData = static_cast<NiCollisionData*>(pkObj1->GetCollisionObject());
        NiCollisionData* secondData = static_cast<NiCollisionData*>(pkObj2->GetCollisionObject());

        if (firstData->GetWorldVertices() && secondData->GetWorldVertices())
        {
            NiCollisionData_UpdateWorldVertices(firstData);
            NiCollisionData_UpdateWorldVertices(secondData);

            firstData->CreateOBB(kRecord0.GetBinSize());
            secondData->CreateOBB(kRecord1.GetBinSize());

            return firstData->FindOBBCollisions(fDeltaTime, secondData, kRecord0.GetRoot(), kRecord1.GetRoot(),
                                                kRecord0.GetAVObject(), kRecord1.GetAVObject(),
                                                kRecord0.GetMaxDepth(), kRecord1.GetMaxDepth(), bCollision);
        }

        return NiCollisionUtils::TriToBndVolFindIntersect(fDeltaTime, pkObj1, pkObj2, true, kIntr, bCollision);
    }
}
}   // namespace ns_NiCollisionTraversals_Find_OBBvsABV

// @f4 0x141bde230  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1602
namespace ns_NiCollisionTraversals_Find_TRIvsTRI {
struct NiAVObject;
struct Entry;
struct Node;
struct Item;

struct NiAVObject
{
    uint8_t unknown000[0x100];
    Node* m_spCollisionObject_m_pObject;
};

struct Entry
{
    uint8_t unknown000[0x100];
    Item* unknown100;
};

struct Node
{
    uint8_t unknown000[0x60];
    int64_t unknown060;
};

struct Item
{
    uint8_t unknown000[0x60];
    int64_t unknown060;
};

void NiCollisionData_CreateWorldVertices(void*);  // NiCollisionData::CreateWorldVertices (src: PDB 1.10.155)
void NiCollisionData_UpdateWorldVertices(void*);  // NiCollisionData::UpdateWorldVertices (src: PDB 1.10.155)
int NiCollisionUtils_TriTriFindIntersect(float, NiAVObject*, Entry*, bool, void*, void*);  // NiCollisionUtils::TriTriFindIntersect (src: PDB 1.10.155)

namespace NiCollisionTraversals {
    int Find_TRIvsTRI(float, NiAVObject*, Entry*, bool, void*, void*);
}

// src: PDB 1.10.155 (function name, parameter names, class names)
int NiCollisionTraversals::Find_TRIvsTRI(float fDeltaTime, NiAVObject* pkObj1, Entry* pkObj2, bool bNormals, void* kIntr, void* bCollision)
{
    Node* node;
    Item* item;
    int value;

    node = pkObj1->m_spCollisionObject_m_pObject;
    item = pkObj2->unknown100;
    if (node->unknown060 == 0)
    {
        NiCollisionData_CreateWorldVertices(node);
    }
    if (item->unknown060 == 0)
    {
        NiCollisionData_CreateWorldVertices(item);
    }
    NiCollisionData_UpdateWorldVertices(node);
    NiCollisionData_UpdateWorldVertices(item);
    value = NiCollisionUtils_TriTriFindIntersect(fDeltaTime, pkObj1, pkObj2, true, kIntr, bCollision);
    return value;
}
}   // namespace ns_NiCollisionTraversals_Find_TRIvsTRI

// @f4 0x141bde2d0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1626
namespace ns_NiCollisionTraversals_Find_ABVvsABV {
struct Arg1;
struct Arg2;
struct Arg4;
struct Arg5;
struct Type4_100;
struct Type5_100;

struct Arg1
{
	char pad00[0x100];
	Type5_100* p100;
};

struct Arg2
{
	char pad00[0x100];
	Type4_100* p100;
};

struct Member20_Arg4
{
	char data[0x4];
};

struct Member24_Arg4
{
	char data[0xc];
};

struct Member30_Arg4
{
	char data[0xc];
};

struct Member3c_Arg4
{
	char data[0x8];
};

struct Arg4
{
	char pad00[0x20];
	Member20_Arg4 k20;
	Member24_Arg4 k24;
	Member30_Arg4 k30;
	Member3c_Arg4 k3c;
};

struct Arg5
{
	unsigned char u0;
};

struct Type4_100
{
	char pad00[0x30];
	unsigned int u30;
};

struct Type5_100
{
	char pad00[0x30];
	unsigned int u30;
};

unsigned char NiCollisionUtils_BoundingVolumeFindIntersect(void*, Arg1*, Arg2*, void*, void*, unsigned char, void*, void*);
unsigned int NiCollisionData_FindCollisionProcessing(Type5_100*, Arg4*, unsigned int, unsigned int);

unsigned int NiCollisionTraversals_Find_ABVvsABV(void*, Arg1* pkObj1, Arg2* pkObj2, bool bCalcNormals, Arg4* kIntr, Arg5* bCollision)
{
	Type5_100* p1002 = pkObj1->p100;
	Type4_100* p1003 = pkObj2->p100;
	unsigned char k3c2 = NiCollisionUtils_BoundingVolumeFindIntersect(&kIntr->k30, pkObj1, pkObj2, &kIntr->k20, &kIntr->k24, (unsigned char)((unsigned char)bCalcNormals), &kIntr->k30, &kIntr->k3c);
	if ((unsigned char)k3c2)
	{
	bCollision->u0 = 1;
	return NiCollisionData_FindCollisionProcessing(p1002, kIntr, p1002->u30, p1003->u30);

	}
	return 0;
}
}   // namespace ns_NiCollisionTraversals_Find_ABVvsABV

// @f4 0x141bde370  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1661
namespace ns_NiCollisionTraversals_Test_NIBOUNDvsNIBOUND {
struct CollisionState {
    uint32_t GetLayer() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x30); }
    int NiCollisionData_TestCollisionProcessing(uint32_t layerA, uint32_t layerB);
};

struct NiAVObject {
    CollisionState* GetState() const {
        return *reinterpret_cast<CollisionState* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100);
    }
};

bool NiCollisionUtils_BoundingVolumeTestIntersect(float time, NiAVObject* bodyA, NiAVObject* bodyB);

// Tests the pair at the given time; reports a contact and whether the pair's layers collide.
int NiCollisionTraversals_Test_NIBOUNDvsNIBOUND(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, bool* bCollision) {
    if (NiCollisionUtils_BoundingVolumeTestIntersect(fDeltaTime, pkObj1, pkObj2)) {
        *bCollision = true;
        CollisionState* state = pkObj1->GetState();
        if (state->NiCollisionData_TestCollisionProcessing(state->GetLayer(), pkObj2->GetState()->GetLayer()) == 1)
            return 1;
    }
    return 0;
}
}   // namespace ns_NiCollisionTraversals_Test_NIBOUNDvsNIBOUND

// @f4 0x141bde3e0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1693
namespace ns_NiCollisionTraversals_Test_OBBvsOBB {
class NiAVObject;

class NiPoint3;
class NiCollisionData
{
public:
	void NiCollisionData_CreateWorldVertices();  // builds the model data
	void NiCollisionData_UpdateWorldVertices();  // updates the world data
	void CreateOBB(int iBinaryOBBLevel);
	bool TestOBBCollisions(float fDeltaTime, NiCollisionData* pkTestData, NiAVObject* pkRoot0, NiAVObject* pkRoot1, int iMaxDepth0, int iMaxDepth1);

	uint8_t unk00[0x60];
	NiPoint3* m_pkModelData;  // 60
};

class NiAVObject
{
public:
	uint8_t unk00[0x100];
	NiCollisionData* m_spCollisionObject;  // 100
};

namespace NiCollisionGroup
{
	struct Record
	{
		uint64_t unk00;          // 00
		uint64_t unk08;          // 08
		NiAVObject* m_pkRoot;    // 10
		int m_iMaxDepth;         // 18
		int m_iBinaryOBBLevel;   // 1C
	};
}

namespace NiCollisionTraversals
{
	bool Test_OBBvsOBB(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1);

	// src: PC_PDB_2019 0x141bde3e0
	bool Test_OBBvsOBB(float fDeltaTime, NiAVObject* pkObj1, NiAVObject* pkObj2, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1)
	{
		NiCollisionData* pkData0 = pkObj1->m_spCollisionObject;
		NiCollisionData* pkData1 = pkObj2->m_spCollisionObject;
		if (!pkData0->m_pkModelData)
			pkData0->NiCollisionData_CreateWorldVertices();
		if (!pkData1->m_pkModelData)
			pkData1->NiCollisionData_CreateWorldVertices();
		pkData0->NiCollisionData_UpdateWorldVertices();
		pkData1->NiCollisionData_UpdateWorldVertices();
		pkData0->CreateOBB(kRecord0.m_iBinaryOBBLevel);
		pkData1->CreateOBB(kRecord1.m_iBinaryOBBLevel);
		NiAVObject* pkRoot0 = kRecord0.m_pkRoot;
		NiAVObject* pkRoot1 = kRecord1.m_pkRoot;
		const int iDepth0 = kRecord0.m_iMaxDepth;
		const int iDepth1 = kRecord1.m_iMaxDepth;
		return pkData0->TestOBBCollisions(fDeltaTime, pkData1, pkRoot0, pkRoot1, iDepth0, iDepth1);
	}
}
}   // namespace ns_NiCollisionTraversals_Test_OBBvsOBB

// @f4 0x141bde4b0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1717
// src: PC_PDB_2019 0x141bde4b0 (declaration types; members are read and written at byte offsets)

bool NiCollisionData_TestOBBCollisions(uint8_t*, float, uint8_t*, uint8_t*, uint8_t*, int32_t, int32_t);
void NiCollisionData_CreateWorldVertices(uint64_t);
void NiCollisionData_UpdateWorldVertices(uint64_t);
void NiCollisionData_CreateOBB(uint8_t*, int32_t);

bool NiCollisionTraversals_Test_OBBvsTRI(float fDeltaTime, uint8_t* pkObj1, uint8_t* pkObj2, uint8_t* kRecord0, uint8_t* kRecord1)
{
    uint64_t t0;
    uint64_t t1;
    uint32_t t2;
    uint32_t t3;
    uint64_t t4;
    uint64_t t5;
    bool testOBBCollisions;
    t0 = *(uint64_t *)&((fields::NiAVObject *)pkObj1)->m_spCollisionObject_m_pObject;
    t1 = *(uint64_t *)&((fields::NiAVObject *)pkObj2)->m_spCollisionObject_m_pObject;
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x60) == (uint64_t)0)) {
        NiCollisionData_CreateWorldVertices(t0);
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x60) == (uint64_t)0)) {
        NiCollisionData_CreateWorldVertices(t1);
    }
    NiCollisionData_UpdateWorldVertices(t0);
    NiCollisionData_UpdateWorldVertices(t1);
    NiCollisionData_CreateOBB((uint8_t*)t0, (int32_t)*(uint32_t*)(kRecord0 + 0x1c));
    NiCollisionData_CreateOBB((uint8_t*)t1, (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)kRecord1 + 0x1c));
    t2 = *(uint32_t*)((uint8_t*)(uint8_t*)kRecord1 + 0x18);
    t3 = *(uint32_t*)(kRecord0 + 0x18);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)kRecord1 + 0x10);
    t5 = *(uint64_t*)(kRecord0 + 0x10);
    testOBBCollisions = NiCollisionData_TestOBBCollisions((uint8_t*)t0, fDeltaTime, (uint8_t*)t1, (uint8_t*)t5, (uint8_t*)t4, (int32_t)t3, (int32_t)t2);
    return testOBBCollisions;
}

// @f4 0x141bde580  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1744
namespace ns_NiCollisionTraversals_Test_OBBvsABV {
// The collision object reached through each source.  src: reasoned name
struct CollisionObject { uint8_t m_pad00[0x60]; void* m_field60; };
// A collision source: its object pointer sits at +0x100.  src: reasoned name
struct CollisionSource { uint8_t m_pad00[0x100]; CollisionObject* m_object; };
// The per-source transform parameters.  src: reasoned name
struct TransformParams { uint8_t m_pad00[0x10]; void* m_field10; uint32_t m_field18; uint32_t m_field1c; };
// The extra argument used by the general intersection routine.  src: reasoned name
struct ExtraParams { uint8_t m_pad00[0x10]; };

// Updates the object before the intersection test.  src: traced callee
extern "C" void NiCollisionData_UpdateWorldVertices(CollisionObject* object);
// Stores a per-object value used by the test.  src: traced callee
extern "C" void NiCollisionData_CreateOBB(CollisionObject* object, uint32_t value);
// Runs the narrow-phase intersection test.  src: traced callee
extern "C" bool NiCollisionData_TestOBBCollisions(CollisionObject* first, float distance,
                              CollisionObject* second, void* firstData,
                              void* secondData, uint32_t firstExtra,
                              uint32_t secondExtra);
// Runs the general intersection test.  src: traced callee
extern "C" bool NiCollisionUtils_TriToBndVolTestIntersect(float distance, CollisionSource* first,
                              CollisionSource* second, ExtraParams* extra);

// Tests two collision sources against each other, using the quick path when
// both objects have their bounding data.  src: reasoned name
int TestIntersection(float fDeltaTime, CollisionSource* pkObj1,
                      CollisionSource* pkObj2, TransformParams* kRecord0,
                      TransformParams* kRecord1, ExtraParams* bCollision)
{
    CollisionObject* objectA = pkObj1->m_object;
    CollisionObject* objectB = pkObj2->m_object;

    if (objectA->m_field60 == 0 || objectB->m_field60 == 0)
        return NiCollisionUtils_TriToBndVolTestIntersect(fDeltaTime, pkObj1, pkObj2, bCollision);

    NiCollisionData_UpdateWorldVertices(objectA);
    NiCollisionData_UpdateWorldVertices(objectB);
    NiCollisionData_CreateOBB(objectA, kRecord0->m_field1c);
    NiCollisionData_CreateOBB(objectB, kRecord1->m_field1c);

    void* firstData = kRecord0->m_field10;
    void* secondData = kRecord1->m_field10;
    uint32_t firstExtra = kRecord0->m_field18;
    uint32_t secondExtra = kRecord1->m_field18;
    return NiCollisionData_TestOBBCollisions(objectA, fDeltaTime, objectB, firstData, secondData,
                         firstExtra, secondExtra);
}
}   // namespace ns_NiCollisionTraversals_Test_OBBvsABV

// @f4 0x141bde650  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1768
namespace ns_NiCollisionTraversals_Test_TRIvsTRI {
struct NiAVObject;
struct Type1_100;
struct Arg2;
struct Type3_100;

struct NiAVObject
{
	char pad00[0x100];
	Type1_100* p100;
};

struct Type1_100
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Arg2
{
	char pad00[0x100];
	Type3_100* p100;
};

struct Type3_100
{
	char pad00[0x60];
	unsigned __int64 u60;
};

void NiCollisionData_CreateWorldVertices(void*);
void NiCollisionData_UpdateWorldVertices(void*);
void NiCollisionUtils_TriTriTestIntersect(float, NiAVObject*, Arg2*, unsigned __int64);

void NiCollisionTraversals_Test_TRIvsTRI(float fDeltaTime, NiAVObject* pkObj1, Arg2* pkObj2, unsigned __int64 bCollision)
{
	Type1_100* p1002 = pkObj1->p100;
	Type3_100* p1003 = pkObj2->p100;
	if (!pkObj1->p100->u60)
	{
	NiCollisionData_CreateWorldVertices(p1002);
	}
	if (!p1003->u60)
	{
	NiCollisionData_CreateWorldVertices(p1003);
	}
	NiCollisionData_UpdateWorldVertices(p1002);
	NiCollisionData_UpdateWorldVertices(p1003);
	NiCollisionUtils_TriTriTestIntersect(fDeltaTime, pkObj1, pkObj2, bCollision);
}
}   // namespace ns_NiCollisionTraversals_Test_TRIvsTRI

// @f4 0x141bde6f0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1791
namespace ns_NiCollisionTraversals_Test_TRIvsABV {
uint8_t NiCollisionUtils_TriToBndVolTestIntersect();

int NiCollisionTraversals_Test_TRIvsABV() { return NiCollisionUtils_TriToBndVolTestIntersect(); }
}   // namespace ns_NiCollisionTraversals_Test_TRIvsABV

// @f4 0x141bde710  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1798
namespace ns_NiCollisionTraversals_Test_ABVvsABV {
struct NiAVObject;
struct Entry;
struct Node;
struct Item;

struct NiAVObject
{
    uint8_t unknown000[0x100];
    Entry* m_spCollisionObject_m_pObject;
};

struct Entry
{
    uint8_t unknown000[0x30];
    uint32_t unknown030;
};

struct Node
{
    uint8_t unknown000[0x100];
    Item* unknown100;
};

struct Item
{
    uint8_t unknown000[0x30];
    uint32_t unknown030;
};

int NiCollisionData_TestCollisionProcessing(Entry*, uint32_t, uint32_t);
bool NiCollisionUtils_BoundingVolumeTestIntersect(float, NiAVObject*, Node*);  // NiCollisionUtils::BoundingVolumeTestIntersect (src: PDB 1.10.155)

namespace NiCollisionTraversals {
    int Test_ABVvsABV(float, NiAVObject*, Node*, uint8_t*);
}

// src: PDB 1.10.155 (function name, parameter names, class names)
int NiCollisionTraversals::Test_ABVvsABV(float fDeltaTime, NiAVObject* pkObj1, Node* pkObj2, uint8_t* bCollision)
{
    bool flag;
    int value;

    flag = NiCollisionUtils_BoundingVolumeTestIntersect(fDeltaTime, pkObj1, pkObj2);
    if (flag)
    {
        *bCollision = 1;
        value = NiCollisionData_TestCollisionProcessing(pkObj1->m_spCollisionObject_m_pObject, pkObj1->m_spCollisionObject_m_pObject->unknown030, pkObj2->unknown100->unknown030);
        if (value == 1)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_NiCollisionTraversals_Test_ABVvsABV

// @f4 0x141bde790  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1117

class NiCollisionGroup
{
public:
    class Record
    {
    public:
        enum IntersectCacheMode
        {
        };

        bool m_bLocked;                        // +0x0
        IntersectCacheMode m_eIntersectCache;  // +0x4
        NiAVObject* m_pkRoot;                  // +0x8
        NiAVObject* m_pkObject;                // +0x10
        int32_t m_iMaxDepth;                   // +0x18
        int32_t m_iBinSize;                    // +0x1c
    };

    class Intersect
    {
    public:
        NiAVObject* pkRoot0;            // +0x0
        NiAVObject* pkRoot1;            // +0x8
        NiAVObject* pkObj0;             // +0x10
        NiAVObject* pkObj1;             // +0x18
        float fTime;                    // +0x20
        NiPoint3 kPoint;                // +0x24
        NiPoint3 kNormal0;              // +0x30
        NiPoint3 kNormal1;              // +0x3c
        const NiPoint3** appkTri1;      // +0x48
        const NiPoint3** appkTri2;      // +0x50
    };
};

class NiCollisionData
{
public:
    enum CollisionTest
    {
        OBB_OBB,
        OBB_TRI,
        OBB_ABV,
        OBB_NIBOUND,
        TRI_TRI,
        TRI_ABV,
        TRI_NIBOUND,
        ABV_ABV,
        ABV_NIBOUND,
        NIBOUND_NIBOUND
    };

    static CollisionTest GetCollisionTestType(NiAVObject* pkObj0, NiAVObject* pkObj1);
};

namespace NiCollisionUtils
{
    int TriToBndVolFindIntersect(float fTime, NiAVObject* pkObj0, NiAVObject* pkObj1, bool bCalcNormals,
        NiCollisionGroup::Intersect& kIntr, bool& bCollision);
}

namespace NiCollisionTraversals
{
    int Find_NIBOUNDvsNIBOUND(float fDeltaTime, NiAVObject* pkObj0, NiAVObject* pkObj1, bool bCalcNormals,
        NiCollisionGroup::Intersect& kIntr, bool& bCollision);
    int Find_OBBvsOBB(float fDeltaTime, NiAVObject* pkObj0, NiAVObject* pkObj1, NiCollisionGroup::Record& kRecord0,
        NiCollisionGroup::Record& kRecord1, bool& bCollision);
    int Find_OBBvsTRI(float fDeltaTime, NiAVObject* pkObj0, NiAVObject* pkObj1, NiCollisionGroup::Record& kRecord0,
        NiCollisionGroup::Record& kRecord1, bool& bCollision);
    int Find_OBBvsABV(float fDeltaTime, NiAVObject* pkObj0, NiAVObject* pkObj1, NiCollisionGroup::Record& kRecord0,
        NiCollisionGroup::Record& kRecord1, bool bCalcNormals, NiCollisionGroup::Intersect& kIntr, bool& bCollision);
    int Find_TRIvsTRI(float fDeltaTime, NiAVObject* pkObj0, NiAVObject* pkObj1, bool bCalcNormals,
        NiCollisionGroup::Intersect& kIntr, bool& bCollision);
    int Find_ABVvsABV(float fDeltaTime, NiAVObject* pkObj0, NiAVObject* pkObj1, bool bCalcNormals,
        NiCollisionGroup::Intersect& kIntr, bool& bCollision);

    int HandleCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0, NiCollisionGroup::Record& kRecord1,
        NiCollisionGroup::Intersect& kIntr, bool& bCollision);
}

// src: PC_PDB_2019 0x141bde790
int NiCollisionTraversals::HandleCollisions(float fDeltaTime, NiCollisionGroup::Record& kRecord0,
    NiCollisionGroup::Record& kRecord1, NiCollisionGroup::Intersect& kIntr, bool& bCollision)
{
    bCollision = false;

    NiAVObject* pkObj0 = kRecord0.m_pkObject;
    NiAVObject* pkObj1 = kRecord1.m_pkObject;

    kIntr.pkRoot0 = kRecord0.m_pkRoot;
    kIntr.pkObj0 = kRecord0.m_pkObject;
    kIntr.pkRoot1 = kRecord1.m_pkRoot;
    kIntr.pkObj1 = kRecord1.m_pkObject;

    switch (NiCollisionData::GetCollisionTestType(pkObj0, pkObj1))
    {
    case NiCollisionData::OBB_NIBOUND:
    case NiCollisionData::ABV_NIBOUND:
    case NiCollisionData::NIBOUND_NIBOUND:
        return Find_NIBOUNDvsNIBOUND(fDeltaTime, pkObj0, pkObj1, true, kIntr, bCollision);
    case NiCollisionData::OBB_OBB:
        return Find_OBBvsOBB(fDeltaTime, pkObj0, pkObj1, kRecord0, kRecord1, bCollision);
    case NiCollisionData::OBB_TRI:
        return Find_OBBvsTRI(fDeltaTime, pkObj0, pkObj1, kRecord0, kRecord1, bCollision);
    case NiCollisionData::OBB_ABV:
        return Find_OBBvsABV(fDeltaTime, pkObj0, pkObj1, kRecord0, kRecord1, true, kIntr, bCollision);
    case NiCollisionData::TRI_TRI:
        return Find_TRIvsTRI(fDeltaTime, pkObj0, pkObj1, true, kIntr, bCollision);
    case NiCollisionData::TRI_ABV:
    case NiCollisionData::TRI_NIBOUND:
        return NiCollisionUtils::TriToBndVolFindIntersect(fDeltaTime, pkObj0, pkObj1, true, kIntr, bCollision);
    case NiCollisionData::ABV_ABV:
        return Find_ABVvsABV(fDeltaTime, pkObj0, pkObj1, true, kIntr, bCollision);
    }

    return 0;
}

// @f4 0x141bde960  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1350
namespace ns_NiCollisionTraversals_FindIntersectionsSwitchNode {

struct NiPick  // src: PC_PDB_2019 0x141bde960
{
    enum PickType
    {
        FIND_ALL = 0,
        FIND_FIRST = 1,
        FIND_LAST = 2
    };

    enum SortType
    {
        SORT = 0,
        NO_SORT = 1
    };

    PickType m_ePickType;          // 0x00
    SortType m_eSortType;          // 0x04
    int m_eIntersectType;          // 0x08
    int m_eCoordinateType;         // 0x0C
    bool m_bFrontOnly;             // 0x10
    bool m_bObserveAppCullFlag;    // 0x11
    char pad0[6];                  // 0x12
    NiAVObject* m_spRoot;                // 0x18

    struct Results                 // 0x20
    {
        char pad0[0x18];
        unsigned int m_uiValidResults;  // 0x18
    } m_pickResults;

    void* m_pLastAddedRecord;      // 0x40
    bool m_bReturnTexture;         // 0x48
    bool m_bReturnNormal;          // 0x49
    bool m_bReturnSmoothNormal;    // 0x4A
    bool m_bReturnColor;           // 0x4B
};


NiAVObject* NiSwitchNode_GetActiveChild(NiSwitchNode* pkSwitch);  // NiSwitchNode::GetActiveChild

bool NiCollisionTraversals_FindIntersections(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick,
                   NiAVObject* pkObject);  // NiCollisionTraversals::FindIntersections

struct NiCollisionTraversals  // src: PC_PDB_2019 0x141bde960
{
    static bool FindIntersectionsSwitchNode(const NiPoint3& kOrigin, const NiPoint3& kDir,
                                            NiPick& kPick, NiSwitchNode* pkSwitch);
};

// Collects the first hit below the active child of a switch node.
bool NiCollisionTraversals::FindIntersectionsSwitchNode(const NiPoint3& kOrigin, const NiPoint3& kDir,
                                                        NiPick& kPick, NiSwitchNode* pkSwitch)
{
    bool found = false;

    if (pkSwitch->m_iIndex >= 0)
    {
        if (kPick.m_ePickType == NiPick::FIND_FIRST && kPick.m_eSortType == NiPick::NO_SORT &&
            kPick.m_pickResults.m_uiValidResults != 0)
            return true;

        NiAVObject* pkActiveChild = NiSwitchNode_GetActiveChild(pkSwitch);
        if (pkActiveChild != nullptr)
        {
            if (NiCollisionTraversals_FindIntersections(kOrigin, kDir, kPick, pkActiveChild) != 0)
                found = true;
        }
    }

    return found;
}
}   // namespace ns_NiCollisionTraversals_FindIntersectionsSwitchNode

// @f4 0x141bdea40  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTSmartPointer_NiCollisionTraversals_IFindIntersections_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141bdea90  bscore/bstarrayalg.h:220
namespace ns_Find_BSTSmartPointer_NiCollisionTraversals_IFindIntersections_BSTSmartPointerIntrusiveRefCount_BSTArray {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    int32_t Find_BSTSmartPointer_NiCollisionTraversals_IFindIntersections_BSTSmartPointerIntrusiveRefCount_BSTArray(void* const& key) const;
};

int32_t PointerArray::Find_BSTSmartPointer_NiCollisionTraversals_IFindIntersections_BSTSmartPointerIntrusiveRefCount_BSTArray(void* const& arValue) const
{
    int32_t result = -1;
    uint32_t index = 0;
    while (index < count && result == -1)
    {
        if (entries[index] == arValue)
            result = static_cast<int32_t>(index);
        ++index;
    }
    return result;
}
}   // namespace ns_Find_BSTSmartPointer_NiCollisionTraversals_IFindIntersections_BSTSmartPointerIntrusiveRefCount_BSTArray

// @f4 0x141bdeae0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_NiCollisionTraversals {
struct Key;
struct IFindIntersections
{
    virtual ~IFindIntersections();
    virtual bool Matches(const Key* key);
    long references;
};
struct EntryArray
{
    IFindIntersections** data;
    uint64_t capacity;
    uint32_t count;
};
struct FindApplicableTest
{
    const Key* pNode;
    IFindIntersections* pApplicableTest;

    void Select(IFindIntersections* entry)
    {
        IFindIntersections* previous = pApplicableTest;
        if (entry != previous)
        {
            if (entry)
                _InterlockedIncrement(&entry->references);
            pApplicableTest = entry;
            if (previous && _InterlockedDecrement(&previous->references) == 0)
                delete previous;
        }
    }

    uint32_t Visit(IFindIntersections* const& slot)
    {
        uint32_t result = 1;
        if (slot->Matches(pNode))
        {
            Select(slot);
            result = 0;
        }
        return result;
    }
};

struct EntryIterator
{
    IFindIntersections** position;

    explicit EntryIterator(IFindIntersections** start) : position(start) {}
    IFindIntersections*& operator*() const { return *position; }
    void operator++() { ++position; }
    bool operator!=(const EntryIterator& end) const { return position != end.position; }
};

uint32_t BSTArray_ForEach_NiCollisionTraversals(const EntryArray* entries, FindApplicableTest* functor)
{
    EntryIterator current(entries->count == 0 ? 0 : entries->data);
    EntryIterator end(entries->count == 0 ? 0 : entries->data + entries->count);
    uint32_t result = 1;
    for (; current != end; ++current)
    {
        EntryIterator& cursor = current;
        result = functor->Visit(*cursor);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_NiCollisionTraversals

// @f4 0x141bdebb0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTSmartPointer_NiCollisionTraversals_IFindIntersections_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor {
// Private type for IsInArray_BSTSmartPointer_NiCollisionTraversals_IFindIntersections_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_BSTSmartPointer_NiCollisionTraversals_IFindIntersections_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(PointerArray* arArray, void* const* arValue)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->count; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->items[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_BSTSmartPointer_NiCollisionTraversals_IFindIntersections_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor

// @f4 0x141bdec10  bscore/bstarrayalg.h:310
namespace ns_IsInArray_NiCollisionTraversals {
namespace NiCollisionTraversals
{
// Interface for collision intersection testing traversals.  src: PDB 1.10.155
struct IFindIntersections
{
};
}

// Smart pointer wrapping intrusive reference counting.  src: PDB 1.10.155
template <class T>
struct BSTSmartPointer
{
    T* pPtr;
};

typedef BSTSmartPointer<NiCollisionTraversals::IFindIntersections> IntersectionTestPtr;

// Heap-backed array of collision intersection test pointers; the shared base supplies the element count.
struct IntersectionTestArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// IsInArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator,BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount> >  // src: PDB 1.10.155
bool IsInArray_NiCollisionTraversals(const IntersectionTestArray* arArray, const IntersectionTestPtr* arValue)
{
    uint32_t iSize = arArray->size;
    int foundIndex = -1;
    uint32_t index = 0;

    if (iSize == 0)
        goto done;
    size_t byteOffset = 0;
scan:
    if (foundIndex != -1)
        goto done;
    if (*(NiCollisionTraversals::IFindIntersections**)((char*)arArray->data + byteOffset) == arValue->pPtr)
        foundIndex = (int)index;
    ++index;
    byteOffset += sizeof(IntersectionTestPtr);
    if (index < iSize)
        goto scan;
done:
    return foundIndex != -1;
}
}   // namespace ns_IsInArray_NiCollisionTraversals

// @f4 0x141bdec70  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_NiCollisionTraversals {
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
RecordArray* BSTArray_ctor_NiCollisionTraversals(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_NiCollisionTraversals

// @f4 0x141bdecf0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:64
namespace ns_NiCollisionTraversals_InstalledIntersectionTests_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// NiCollisionTraversals_InstalledIntersectionTests_ctor: construct the array allocator and base, then return it.
void* NiCollisionTraversals_InstalledIntersectionTests_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_NiCollisionTraversals_InstalledIntersectionTests_ctor

// @f4 0x141bdede0  gamebryo/corelibs/nicollision/NiPick.inl:176
namespace ns_NiPick_Record_ctor {
// src: PC_PDB_2019 0x141bdede0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)





// src: PDB 1.10.155 (member); the assignment takes the new object, stores it, then releases the old one, as the game
// does
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* pObject)
    {
        T* previous = m_pObject;
        if (previous != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (members, constructors, assignment)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};


// src: PDB 1.10.155 (members, the constructor over four components)
class NiColorA
{
public:
    NiColorA(float red = 0.0f, float green = 0.0f, float blue = 0.0f, float alpha = 0.0f)
        : r(red), g(green), b(blue), a(alpha)
    {
    }

    float r;
    float g;
    float b;
    float a;
};

// NiPoint3::ZERO, NiPoint2::ZERO and NiColorA::BLACK (src: PDB 1.10.155), static members the shared map does not name
extern const NiPoint3 NiPoint3_ZERO;
extern const NiPoint2 NiPoint2_ZERO;
extern const NiColorA NiColorA_BLACK;

// src: PDB 1.10.155 (nested class, members, the constructor, Initialize and their parameters)
class NiPick
{
public:
    class Record
    {
    public:
        Record(NiAVObject* pObject);

        // Fallout 4's form, as its out-of-line copy reads: the object taken, the proxy parent dropped
        void Initialize(NiAVObject* pObject)
        {
            m_spObject = pObject;
            m_spProxyParent = 0;
        }

    private:
        NiPointer<NiAVObject> m_spObject;
        NiPoint3 m_intersect;
        NiPoint3 m_normal;
        float m_fDistance;
        NiPoint2 m_texture;
        NiPointer<NiNode> m_spProxyParent;
        unsigned short m_usTriangleIndex;
        unsigned short m_usVertexIndex[3];
        NiColorA m_color;
    };
};

// A pick record of pObject: no intersection, normal or texture point yet, no vertices, black.
NiPick::Record::Record(NiAVObject* pObject)
    : m_intersect(NiPoint3_ZERO), m_normal(NiPoint3_ZERO), m_fDistance(0.0f), m_texture(NiPoint2_ZERO),
      m_usTriangleIndex(0)
{
    Initialize(pObject);
    memset(m_usVertexIndex, 0, sizeof(m_usVertexIndex));
    m_color = NiColorA_BLACK;
}
}   // namespace ns_NiPick_Record_ctor

// @f4 0x141bdeef0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_NiCollisionTraversals {
// A reference-counted object stored in the array.  src: reasoned name
struct ScrapObject {
    void** vtable;     // +0x00
    volatile long refCount; // +0x08
};

typedef void (*DeleteObject)(ScrapObject* object, uint32_t flags);

// An array of scrap objects.  src: reasoned name
struct ScrapObjectArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    uint32_t size;                    // +0x10
};

void BSTArrayBase_dtor(void* member);
void BSTArrayHeapAllocator_dtor(void* self);

// Releases every object in the array and frees its storage.  src: reasoned name
void BSTArray_dtor_NiCollisionTraversals(ScrapObjectArray* self, void* unused)
{
    ScrapObject** data = (ScrapObject**)self->allocator.data;
    if (data != NULL) {
        uint32_t count = self->size;
        if (count != 0) {
            ScrapObject** p = data;
            uint64_t remaining = count;
            do {
                ScrapObject* object = *p;
                if (object != NULL) {
                    if (_InterlockedDecrement(&object->refCount) == 0)
                        ((DeleteObject)object->vtable[0])(object, 1);
                }
                ++p;
            } while (--remaining);
        }

        self->allocator.Deallocate();
        self->size = 0;
    }

    BSTArrayBase_dtor(&self->size);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_dtor_NiCollisionTraversals

// @f4 0x141bdefe0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_NiCollisionTraversals {
// A reference-counted object; slot 0 is its deleting destructor.
struct IFindIntersections {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    IFindIntersections* object;

    SmartPointer* BSTSmartPointer_operator_assign_NiCollisionTraversals(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_NiCollisionTraversals(const SmartPointer& aRhs)
{
    IFindIntersections* newObject = aRhs.object;
    IFindIntersections* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_NiCollisionTraversals

// @f4 0x141bdf0d0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:52
namespace ns_NiCollisionTraversals_InstalledIntersectionTests_FindApplicableTest_operator_call {
struct IFindIntersections
{
    virtual ~IFindIntersections();
    virtual bool Accepts(const void* criteria);

    long references;
};

struct CandidateSearch
{
    const void* criteria;
    IFindIntersections* selected;

    uint32_t NiCollisionTraversals_InstalledIntersectionTests_FindApplicableTest_operator_call(IFindIntersections* const& entry);
};

uint32_t CandidateSearch::NiCollisionTraversals_InstalledIntersectionTests_FindApplicableTest_operator_call(IFindIntersections* const& arTest)
{
    if (arTest->Accepts(criteria))
    {
        IFindIntersections* next = arTest;
        IFindIntersections* previous = selected;
        if (next != previous)
        {
            if (next)
            {
                _InterlockedIncrement(&next->references);
            }
            selected = next;
            if (previous && _InterlockedDecrement(&previous->references) == 0)
            {
                delete previous;
            }
        }
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_NiCollisionTraversals_InstalledIntersectionTests_FindApplicableTest_operator_call

// @f4 0x141bdf140
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_dtor_NiCollisionTraversals(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x141bdf1b0
namespace ns_NiCollisionTraversals_IFindIntersections_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIFindIntersections@NiCollisionTraversals@@)
namespace NiCollisionTraversals {
    class IFindIntersections : public BSIntrusiveRefCounted {
    public:
        virtual ~IFindIntersections() {}
    };
}

// src: RTTI (slot 0 of NiCollisionTraversals::IFindIntersections's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiCollisionTraversals::IFindIntersections* object, unsigned int flags)
{
    object->NiCollisionTraversals::IFindIntersections::~IFindIntersections();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiCollisionTraversals_IFindIntersections_scalar_deleting_dtor

// @f4 0x141bdf210  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_NiCollisionTraversals {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_NiCollisionTraversals(CountedArray* array, Counted** aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
            if (*aValue) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*aValue)->refCount));
            }
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_NiCollisionTraversals

// @f4 0x141bdf280  gamebryo/corelibs/nimain/NiTArray.inl:203
namespace ns_NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_Add {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetSize(Object* object, uint32_t count, uint16_t capacity);
void NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetAt(Object* object, uint32_t count, void* source);

uint32_t NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_Add(Object* object, void* element)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetSize(object, count + object->unknown016, capacity);
    NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetAt(object, count, element);
    return count;
}
}   // namespace ns_NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_Add

// @f4 0x141bdf2e0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:78
namespace ns_NiCollisionTraversals_InstalledIntersectionTests_AddIntersectionTest {
struct InstalledIntersectionTests
{
    void** pTestsA_pBuffer;
    uint32_t pTestsA_iAllocSize;
    uint32_t unk0c;
    uint32_t pTestsA_iSize;
    uint32_t AddIntersectionTest(void* const& entry);
};

uint32_t BSTArray_Add_NiCollisionTraversals(InstalledIntersectionTests* array, void* const& entry);

uint32_t InstalledIntersectionTests::AddIntersectionTest(void* const& arTest)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < pTestsA_iSize && found == UINT32_MAX; ++index)
    {
        if (pTestsA_pBuffer[index] == arTest)
            found = index;
    }

    if (found != UINT32_MAX)
        return found;

    return BSTArray_Add_NiCollisionTraversals(this, arTest);
}
}   // namespace ns_NiCollisionTraversals_InstalledIntersectionTests_AddIntersectionTest

// @f4 0x141bdf340  gamebryo/corelibs/nicollision/NiPick.inl:376
namespace ns_NiPick_Results_AddNew {

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis(NiAVObject*);
    int m_uiRefCount;
};

struct NiNode
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Record
{
    NiRefObject* m_spObject;
    uint8_t pad8[0x28];
    NiNode* m_spProxyParent;

    Record* NiPick_Record_ctor(NiAVObject*);
};

struct NiTArray
{
    virtual void vf0();
    Record** m8;
    unsigned short m10;
    unsigned short m12;
    unsigned short m14;
    unsigned short m16;

    void NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetSize(unsigned int);
};

struct Results : NiTArray
{
    unsigned int m_uiValidResults;

    Record* NiPick_Results_AddNew(NiAVObject* apArg2);
};

void* NiBSScrapAdapter_AllocateFromBSScrap(unsigned int);

Record* Results::NiPick_Results_AddNew(NiAVObject* pObject)
{
    Record* result3;
    unsigned int uiIndex;
    unsigned int uiMaxSize;
    Record* sub;
    NiRefObject* value4;
    NiNode* value7;
    if (m_uiValidResults < (unsigned int)m12)
    {
        sub = m8[(unsigned int)m_uiValidResults];
        if (sub->m_spObject != (void*)pObject)
        {
            value4 = sub->m_spObject;
            if (pObject != 0)
            {
                _InterlockedIncrement((long*)&pObject->m_uiRefCount);
            }
            sub->m_spObject = (NiRefObject*)pObject;
            if (value4 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value4->m_uiRefCount);
                if (count0 == 0)
                {
                    value4->DeleteThis(pObject);
                }
            }
        }
        if (sub->m_spProxyParent == 0)
        {
            ++m_uiValidResults;
            return sub;
        }
        value7 = sub->m_spProxyParent;
        sub->m_spProxyParent = 0;
        if (_InterlockedDecrement((long*)&value7->m_uiRefCount) != 0)
        {
            ++m_uiValidResults;
            return sub;
        }
        value7->DeleteThis();
        result3 = sub;
    }
    else
    {
        result3 = (Record*)NiBSScrapAdapter_AllocateFromBSScrap(0x50);
        if (result3 != 0)
        {
            result3->NiPick_Record_ctor(pObject);
        }
        uiIndex = m12;
        uiMaxSize = m10;
        if (uiIndex >= uiMaxSize)
        {
            NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetSize(uiIndex + m16);
        }
        if (uiIndex >= m12)
        {
            m12 = (unsigned short)(uiIndex + 1);
            if (result3 != 0)
                m14++;
        }
        else
        {
            if (result3 != 0)
            {
                if (m8[uiIndex] == 0)
                    m14++;
            }
            else
            {
                if (m8[uiIndex] != 0)
                    m14--;
            }
        }
        m8[uiIndex] = result3;
    }
    ++m_uiValidResults;
    return result3;
}
}   // namespace ns_NiPick_Results_AddNew

// @f4 0x141bdf460  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NiCollisionTraversals {
struct BSTSmartPointerNiCollisionTraversals_IFindIntersectionsBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerNiCollisionTraversals_IFindIntersectionsBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerNiCollisionTraversals_IFindIntersectionsBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NiCollisionTraversals

// @f4 0x141bdf4b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_NiCollisionTraversals {
struct IFindIntersections {
    virtual void DeleteThis(uint32_t flags);
    uint32_t uiRefCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_NiCollisionTraversals(RefCountedArray* array, bool abFreeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            IFindIntersections** entry = static_cast<IFindIntersections**>(array->allocator.data);
            do {
                IFindIntersections* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (abFreeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_NiCollisionTraversals

// @f4 0x141bdf530  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_NiCollisionTraversals {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_NiCollisionTraversals(RefObjectPtrArray* a_array, uint32_t aiStartIndex, uint32_t aiCount)
{
    NiRefObject** iter = a_array->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_NiCollisionTraversals

// @f4 0x141bdf640  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_NiCollisionTraversals {
struct BSTSmartPointerNiCollisionTraversals_IFindIntersectionsBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerNiCollisionTraversals_IFindIntersectionsBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerNiCollisionTraversals_IFindIntersectionsBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_NiCollisionTraversals

// @f4 0x141bdf6a0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_NiCollisionTraversals {
struct Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct Ptr {
    Ref* p;
    ~Ptr() {
        Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct Arr {
    Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall Arr::RemoveRange(uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t tail = size - aiIndex - aiHowMany;
    uint32_t moveCnt = aiHowMany;
    if (tail < aiHowMany) {
        moveCnt = tail;
    }
    Ptr* p = &data[aiIndex];
    if (aiHowMany) {
        uint64_t i = aiHowMany;
        do {
            p->~Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, aiIndex, size - moveCnt, moveCnt, 8);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_NiCollisionTraversals

// @f4 0x141bdf760  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:85
namespace ns_NiCollisionTraversals_InstalledIntersectionTests_RemoveIntersectionTest {
struct InstalledIntersectionTests {
    void** pTestsA_pBuffer;
    uint32_t pTestsA_iAllocSize;
    uint32_t unk0c;
    uint32_t pTestsA_iSize;
    void RemoveIntersectionTest(void** value);
};

void BSTArray_RemoveFast_NiCollisionTraversals(InstalledIntersectionTests* list, uint32_t index, int count);

void InstalledIntersectionTests::RemoveIntersectionTest(void** arTest)
{
    uint32_t count = pTestsA_iSize;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (pTestsA_pBuffer[i] == *arTest)
            index = i;
    }

    if (index != ~0u)
        BSTArray_RemoveFast_NiCollisionTraversals(this, index, 1);
}
}   // namespace ns_NiCollisionTraversals_InstalledIntersectionTests_RemoveIntersectionTest

// @f4 0x141bdf7c0  gamebryo/corelibs/nimain/NiTArray.inl:189
namespace ns_NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetAtGrow {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetSize(Object* object, uint32_t index);
void NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetAt(Object* object, uint32_t index, void* context);

uint32_t NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetAtGrow(Object* object, uint32_t uiIndex, void* element)
{
    if (uiIndex >= object->count)
    {
        NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetSize(object, object->offset + uiIndex);
    }
    NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetAt(object, uiIndex, element);
    return uiIndex;
}
}   // namespace ns_NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetAtGrow

// @f4 0x141bdf860  gamebryo/corelibs/nimain/NiTArray.inl:77
namespace ns_NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetSize {
void* NiBSScrapAdapter_AllocateFromBSScrap(unsigned int bytes);void NiBSScrapAdapter_DeallocateFromScrap(void* pointer);
struct Array{virtual void slot0();char** m_pBase;unsigned short m_usMaxSize,m_usSize,m_usESize,m_usGrowBy;static char** Alloc(unsigned int count){return static_cast<char**>(NiBSScrapAdapter_AllocateFromBSScrap(count*sizeof(char*)));} static void Free(char** pointer){NiBSScrapAdapter_DeallocateFromScrap(pointer);} void NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetSize(unsigned short uiMaxSize);};
    void Array::NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetSize(unsigned short uiMaxSize)

    {

        if (uiMaxSize == m_usMaxSize)

            return;

        unsigned short i;

        if (uiMaxSize < m_usSize)

        {

            for (i = uiMaxSize; i < m_usSize; i++)

            {

                if (m_pBase[i] != 0)

                {

                    m_pBase[i] = 0;

                    m_usESize--;

                }

            }

            m_usSize = (unsigned short)uiMaxSize;

        }

        char** pSaveBase = m_pBase;

        m_usMaxSize = (unsigned short)uiMaxSize;

        if (uiMaxSize > 0)

        {

            m_pBase = Alloc(m_usMaxSize);

            for (i = 0; i < m_usSize; i++)

                m_pBase[i] = pSaveBase[i];

            for (i = m_usSize; i < m_usMaxSize; i++)

                m_pBase[i] = 0;

        }

        else

        {

            m_pBase = 0;

        }

        Free(pSaveBase);

    }
}   // namespace ns_NiTArray_NiPick_Record_NiTScrapHeapInterface_NiPick_Record_SetSize

// @f4 0x141bdf970  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:68
namespace ns_NiCollisionTraversals_InstalledIntersectionTests_TestApplies {
class IFindIntersections;
class NiNode;

template <class T, class Policy>
struct BSTSmartPointer
{
	T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

struct FindApplicableTest
{
	NiNode* pNode;
	BSTSmartPointer<IFindIntersections, BSTSmartPointerIntrusiveRefCount> applicableTest;
};

class IFindIntersections
{
public:
	volatile long refCount; // BSIntrusiveRefCounted
	virtual void dtr_IFindIntersections(unsigned int flags) = 0; // vtable slot 0

	void Release()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			dtr_IFindIntersections(1);
	}
};

class InstalledIntersectionTests
{
public:
	void* pTestsA;
public:
    bool TestApplies(NiNode* pkNode, BSTSmartPointer<IFindIntersections, BSTSmartPointerIntrusiveRefCount>& arTestWhichWillApply);
};

extern "C" void BSTArray_ForEach_NiCollisionTraversals(void* pArray, FindApplicableTest* pFunctor);

// src: PC_PDB_2019 0x141bdf970
bool InstalledIntersectionTests::TestApplies(NiNode* pkNode,
	BSTSmartPointer<IFindIntersections, BSTSmartPointerIntrusiveRefCount>& arTestWhichWillApply)
{
	FindApplicableTest test;
	test.pNode = pkNode;
	test.applicableTest.pPtr = nullptr;
	BSTArray_ForEach_NiCollisionTraversals(this, &test);

	if (test.applicableTest.pPtr != nullptr)
	{
		IFindIntersections* pPrevious = arTestWhichWillApply.pPtr;
		if (test.applicableTest.pPtr != pPrevious)
		{
			_InterlockedIncrement(&test.applicableTest.pPtr->refCount);
			arTestWhichWillApply.pPtr = test.applicableTest.pPtr;
			if (pPrevious != nullptr)
				pPrevious->Release();
		}
	}
	bool bApplies = (test.applicableTest.pPtr != nullptr);
	if (test.applicableTest.pPtr != nullptr && _InterlockedDecrement(&test.applicableTest.pPtr->refCount) == 0)
		test.applicableTest.pPtr->dtr_IFindIntersections(1);
	return bApplies;
}
}   // namespace ns_NiCollisionTraversals_InstalledIntersectionTests_TestApplies

// @f4 0x142af06f0  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:97
namespace ns_init_NiCollisionTraversals_gInstalledIntersectionTests {
extern unsigned char NiCollisionTraversals_gInstalledIntersectionTests[];
extern unsigned char NiCollisionTraversals_gInstalledIntersectionTests_at_10[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NiCollisionTraversals_gInstalledIntersectionTests();

void init_NiCollisionTraversals_gInstalledIntersectionTests()
{
    BSTArrayHeapAllocator_ctor(NiCollisionTraversals_gInstalledIntersectionTests);
    BSTArrayBase_ctor(NiCollisionTraversals_gInstalledIntersectionTests_at_10);
    atexit_atonexit(atexit_NiCollisionTraversals_gInstalledIntersectionTests);
}
}   // namespace ns_init_NiCollisionTraversals_gInstalledIntersectionTests

// @f4 0x142bfe1a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NiCollisionTraversals_gInstalledIntersectionTests;
void BSTArray_dtor_NiCollisionTraversals(void *object);

void atexit_NiCollisionTraversals_gInstalledIntersectionTests() { BSTArray_dtor_NiCollisionTraversals(&NiCollisionTraversals_gInstalledIntersectionTests); }
