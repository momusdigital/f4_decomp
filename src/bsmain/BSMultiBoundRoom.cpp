// Functions of bsmain/BSMultiBoundRoom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <DirectXMath.h>
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "types/BSMultiBound.h"
#include "types/BSPortal.h"
#include "types/BSOcclusionShape.h"
#include "types/BSLight.h"
#include "types/BSMultiBoundNode.h"

// @f4 0x141caaa20  bsmain/BSMultiBoundRoom.cpp:343
class BSMultiBoundRoom;

int BSMultiBoundRoom_CreateClone(const BSMultiBoundRoom*)
{
    return 0;
}

// @f4 0x141caaa30  bsmain/BSMultiBoundRoom.cpp:390
class BSMultiBoundRoom;

void BSMultiBoundRoom_LoadBinary(BSMultiBoundRoom*)
{
}

// @f4 0x141caaa40  bsmain/BSMultiBoundRoom.cpp:387
class BSMultiBoundRoom;

void BSMultiBoundRoom_LinkObject(BSMultiBoundRoom*)
{
}

// @f4 0x141caaa50  bsmain/BSMultiBoundRoom.cpp:396
class BSMultiBoundRoom;

bool BSMultiBoundRoom_RegisterStreamables(const BSMultiBoundRoom*)
{
    return true;
}

// @f4 0x141caaa60  bsmain/BSMultiBoundRoom.cpp:393
class BSMultiBoundRoom;

void BSMultiBoundRoom_SaveBinary(BSMultiBoundRoom*)
{
}

// @f4 0x141caaa70  bsmain/BSMultiBoundRoom.cpp:349
void NiObject_IsEqual();

void BSMultiBoundRoom_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}

// @f4 0x141caaa80  bsmain/BSMultiBoundRoom.cpp:34
namespace ns_BSMultiBoundRoom_ctor {
struct MultiBound;
struct ArrayHeap;
struct ArrayCount;
void BSMultiBoundNode_ctor(MultiBound* bound) throw();
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// src: RTTI BSMultiBoundRoom
extern void* BSMultiBoundRoom_vftable[];

// src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A pointer pair with a count.  src: reasoned name
struct Span {
    void* data;
    void* end;
    uint32_t count;
    Span() { count = 0; data = 0; end = 0; }
};

// src: reasoned name
struct MultiBound {
    void** vtable;
    char unknown008[0x100];
    uint64_t flags;
    char unknown110[0x40];
    MultiBound() { BSMultiBoundNode_ctor(this); }
};

// src: RTTI BSMultiBoundRoom
struct RoomHead : MultiBound {
    RoomHead() { vtable = BSMultiBoundRoom_vftable; }
};

// src: RTTI BSMultiBoundRoom
struct MultiBoundRoom : RoomHead {
    Span joints;
    Span portals;
    Span shapes;
    Array rooms;

    MultiBoundRoom();
};

MultiBoundRoom::MultiBoundRoom()
{
    flags |= 0x800;
}
}   // namespace ns_BSMultiBoundRoom_ctor

// @f4 0x141caab20  bsmain/BSMultiBoundRoom.cpp:40
namespace ns_BSMultiBoundRoom_dtor {
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

template<class T, class A = BSTArrayHeapAllocator> struct BSTArray : A, BSTArrayBase {
    void clear() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    ~BSTArray() throw() {
        clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class BSPointerAllocator {
public:
    void Deallocate(void* p) throw();
    unsigned int m_uiCount;
};

template<class T> class NiTPointerAllocator {};

template<class T> struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template<class Allocator, class T> class NiTPointerListBase {
public:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    BSPointerAllocator m_kAllocator;
    ~NiTPointerListBase() throw() { RemoveAll(); }
    void RemoveAll() throw() {
        NiTListItem<T>* pkCurr = m_pkHead;
        while (pkCurr) {
            NiTListItem<T>* pkDel = pkCurr;
            pkCurr = pkCurr->m_pkNext;
            pkDel->m_element = 0;
            m_kAllocator.Deallocate(pkDel);
        }
        m_kAllocator.m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }
};



template<> void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound> >::RemoveAll() throw();

template<class T> class NiTPointerList : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {};


class BSMultiBoundRoom : public BSMultiBoundNode {
public:
    virtual ~BSMultiBoundRoom() throw();

    NiTPointerList<BSPortal*> kPortalList;
    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<NiPointer<BSMultiBound> > kJoinedMultiBoundList;
    BSTArray<BSLight*> kLights;
};

// src: PC_PDB_2019 0x141caab20
BSMultiBoundRoom::~BSMultiBoundRoom()
{
    kPortalList.RemoveAll();
    lOccluderList.RemoveAll();
    kJoinedMultiBoundList.RemoveAll();
    kLights.clear();
}
}   // namespace ns_BSMultiBoundRoom_dtor

// @f4 0x141caacd0  bsmain/BSMultiBoundRoom.cpp:54
namespace ns_BSMultiBoundRoom_OnVisible {
struct BSMultiBoundRoom;
struct Arg1;
struct Type2_128;

struct BSMultiBoundRoom
{
	char pad00[0x128];
	Type2_128* m_kChildren_m_pBase;
	char pad130[0x2];
	unsigned short m_kChildren_m_usSize;
	unsigned short m_kChildren_m_usESize;
	char pad136[0x12];
	unsigned int CullingMode;
	char pad14c[0x14];
	unsigned int kPortalList_m_kAllocator;
};

struct Arg1
{
	char pad00[0x150];
	unsigned __int64 u150;
	unsigned int u158;
	char pad15c[0x2c];
	unsigned __int64 u188;
};

struct Type2_128
{
	unsigned __int64 a0[1];
};

unsigned __int64 BSPortalGraphEntry_GetVisibilityFromMap(unsigned __int64, BSMultiBoundRoom*);
void BSCompoundFrustum_PrethreadOpList(unsigned __int64);
void NiAVObject_Cull(unsigned __int64, Arg1*);

void BSMultiBoundRoom_OnVisible(BSMultiBoundRoom* apThis, Arg1* kCuller)
{
	if (apThis->m_kChildren_m_usESize || apThis->kPortalList_m_kAllocator)
	{
	unsigned __int64 u1502 = kCuller->u150;
	unsigned __int64 u1882 = kCuller->u188;
	unsigned __int64 v2;
	v2 = 0;
	if (u1502)
	{
	unsigned __int64 visibilityFromMap = BSPortalGraphEntry_GetVisibilityFromMap(u1502, apThis);
	v2 = visibilityFromMap;
	}
	unsigned int u1582 = kCuller->u158;
	if (v2 || !((u1582 - 1) & 0xfffffffd))
	{
	unsigned int u1482 = apThis->CullingMode;
	if (((u1482 - 1) & 0xfffffffd))
	{
	if (v2)
	{
	BSCompoundFrustum_PrethreadOpList(v2);
	}
	kCuller->u188 = v2;
	}
	if (u1582 != 3)
	{
	kCuller->u158 = u1482;
	}
	if (0 < apThis->m_kChildren_m_usSize)
	{
	unsigned int index;
	index = 0;
	do
	{
	unsigned __int64 v6 = apThis->m_kChildren_m_pBase->a0[(unsigned __int64)index];
	if (v6)
	{
	NiAVObject_Cull(v6, kCuller);
	}
	index = index + 1;
	} while ((index) < apThis->m_kChildren_m_usSize);
	}
	kCuller->u158 = u1582;
	if (((u1582 - 1) & 0xfffffffd))
	{
	kCuller->u188 = u1882;
	}
	}
	}
}
}   // namespace ns_BSMultiBoundRoom_OnVisible

// @f4 0x141caae00  bsmain/BSMultiBoundRoom.cpp:49
class BSMultiBoundRoom;

BSMultiBoundRoom* BSMultiBoundRoom_GetMultiBoundRoom(BSMultiBoundRoom* self)
{
    return self;
}

// @f4 0x141caae10  bsmain/BSMultiBoundRoom.cpp:143
uint64_t BSPointerAllocator_Allocate(uint64_t);

void BSMultiBoundRoom_AddOccluder(uint64_t self, uint64_t apOccluder)
{
    if (!(apOccluder == 0)) {
        const uint64_t callResult331 = BSPointerAllocator_Allocate((self + 0x178));
        *reinterpret_cast<uint64_t*>(callResult331 + 0x10) = apOccluder;
        *reinterpret_cast<uint64_t*>(callResult331) = 0;
        const uint64_t value491 = *reinterpret_cast<const uint64_t*>(self + 0x170);
        *reinterpret_cast<uint64_t*>(callResult331 + 0x8) = value491;
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(self + 0x170);
        if (!(value601 == 0)) {
            *reinterpret_cast<uint64_t*>(value601) = callResult331;
        } else {
            *reinterpret_cast<uint64_t*>(self + 0x168) = callResult331;
        }
        *reinterpret_cast<uint32_t*>(self + 0x178) = (*reinterpret_cast<const uint32_t*>(self + 0x178) + 1);
        *reinterpret_cast<uint64_t*>(self + 0x170) = callResult331;
    }
}

// @f4 0x141caae90  bsmain/BSMultiBoundRoom.cpp:157
struct KeyedListNode168 {
    KeyedListNode168* next;  // +0x00
    uint64_t unk08;          // +0x08
    uint64_t key;            // +0x10
};

struct KeyedList168 {
    KeyedListNode168* head;  // +0x00
};

void NiTPointerListBase_RemovePos_BSOcclusionShape(KeyedList168* list, KeyedListNode168** node);

class KeyedListOwner168 {
public:
    void BSMultiBoundRoom_RemoveOccluder(uint64_t key);

    uint8_t unk000[0x168];
    KeyedList168 list;  // +0x168
};

static inline KeyedListNode168* FindNode(KeyedList168* list, uint64_t key) {
    KeyedListNode168* node = list->head;
    while (node) {
        const uint64_t* nodeKey = &node->key;
        KeyedListNode168* current = node;
        node = node->next;
        if (key == *nodeKey) {
            return current;
        }
    }
    return nullptr;
}

void KeyedListOwner168::BSMultiBoundRoom_RemoveOccluder(uint64_t key) {
    if (key) {
        KeyedList168* l = &list;
        KeyedListNode168* node = FindNode(l, key);
        if (node) {
            NiTPointerListBase_RemovePos_BSOcclusionShape(l, &node);
        }
    }
}

// @f4 0x141caaef0  bsmain/BSMultiBoundRoom.cpp:169
namespace ns_BSMultiBoundRoom_QPointWithin {


class BSMultiBoundRoom {
public:
    virtual bool QPointWithin(const NiPoint3& point);
};

// src: PC_PDB_2019 0x141caaef0
bool BSMultiBoundRoom::QPointWithin(const NiPoint3& aPoint)
{
    struct JoinedBound {
        JoinedBound* next;
        JoinedBound* previous;
        NiPointer<BSMultiBound> bound;
    };
    struct JoinedBounds {
        JoinedBound* head;
        JoinedBound* tail;
        unsigned int count;
    };

    const char* room = reinterpret_cast<const char*>(this);
    BSMultiBound* primary = *reinterpret_cast<BSMultiBound* const*>(room + 0x140);
    bool inside = primary->GetPointWithin(aPoint);
    const JoinedBounds& joined = *reinterpret_cast<const JoinedBounds*>(room + 0x180);
    if (!inside && joined.count) {
        JoinedBound* node = joined.head;
        while (!inside && node) {
            const NiPointer<BSMultiBound>& bound = node->bound;
            node = node->next;
            inside = bound->GetPointWithin(aPoint);
        }
    }
    return inside;
}
}   // namespace ns_BSMultiBoundRoom_QPointWithin

// @f4 0x141caaf50  bsmain/BSMultiBoundRoom.cpp:195
namespace ns_BSMultiBoundRoom_CheckBound_NiBound {
// src: reasoned. A multi-bound's shape; vtable slots 42 and 43 test it against the argument (1 means fully inside).
class BSMultiBoundShape {
public:
    virtual ~BSMultiBoundShape();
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
    virtual void QType();
    virtual void QMultiBoundRadius();
    virtual uint32_t TestSlot42(void* argument);
    virtual uint32_t TestSlot43(void* argument);
};

// src: RTTI (.?AVBSMultiBound@@); its shape at +0x18
struct BSMultiBound {
    void* vtable;
    void* unk08;
    void* unk10;
    BSMultiBoundShape* shape;  // 18
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct MultiBoundListNode {
    MultiBoundListNode* next;      // 00
    MultiBoundListNode* previous;  // 08
    BSMultiBound* element;         // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline BSMultiBound* const& GetNextBound(MultiBoundListNode*& position)
{
    BSMultiBound* const& element = position->element;
    position = position->next;
    return element;
}

// src: RTTI (.?AVBSMultiBoundRoom@@); fields from these functions
class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
class BSMultiBoundRoom {
public:
    virtual ~BSMultiBoundRoom();

    void* unk008;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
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
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    NiCollisionObject* m_spCollisionObject_m_pObject;
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
    void* unk120;
    void* m_kChildren_m_pBase;
    void* unk130;
    void* unk138;
    BSMultiBound* multiBound;        // 140
    void* unk148;
    void* kPortalList_m_pkHead;
    void* kPortalList_m_pkTail;
    void* unk160;
    void* lOccluderList_m_pkHead;
    void* lOccluderList_m_pkTail;
    void* unk178;
    MultiBoundListNode* portals;     // 180
    void* kJoinedMultiBoundList_m_pkTail;
    uint32_t portalCount;            // 190
};

// src: RTTI (slot 70 of BSMultiBoundRoom's vtable) and a reasoned name. Tests the room's own bound, then each portal's
// bound, keeping the last non-zero answer and stopping once it is 1.
uint32_t TestRoomSlot43(BSMultiBoundRoom* room, void* aTargetBound)
{
    uint32_t result = room->multiBound->shape->TestSlot43(aTargetBound);
    if (result != 1 && room->portalCount != 0) {
        MultiBoundListNode* node = room->portals;
        do {
            if (!node) {
                break;
            }
            BSMultiBound* portal = GetNextBound(node);
            uint32_t portalResult = portal->shape->TestSlot43(aTargetBound);
            if (portalResult != 0) {
                result = portalResult;
            }
        } while (result != 1);
    }
    return result;
}
}   // namespace ns_BSMultiBoundRoom_CheckBound_NiBound

// @f4 0x141caafe0  bsmain/BSMultiBoundRoom.cpp:226
namespace ns_BSMultiBoundRoom_CheckBound_BSMultiBound {
// src: reasoned. A multi-bound's shape; vtable slots 42 and 43 test it against the argument (1 means fully inside).
class BSMultiBoundShape {
public:
    virtual ~BSMultiBoundShape();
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
    virtual void QType();
    virtual void QMultiBoundRadius();
    virtual uint32_t TestSlot42(void* argument);
    virtual uint32_t TestSlot43(void* argument);
};

// src: RTTI (.?AVBSMultiBound@@); its shape at +0x18
struct BSMultiBound {
    void* vtable;
    void* unk08;
    void* unk10;
    BSMultiBoundShape* shape;  // 18
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct MultiBoundListNode {
    MultiBoundListNode* next;      // 00
    MultiBoundListNode* previous;  // 08
    BSMultiBound* element;         // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline BSMultiBound* const& GetNextBound(MultiBoundListNode*& position)
{
    BSMultiBound* const& element = position->element;
    position = position->next;
    return element;
}

// src: RTTI (.?AVBSMultiBoundRoom@@); fields from these functions
class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
class BSMultiBoundRoom {
public:
    virtual ~BSMultiBoundRoom();

    void* unk008;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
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
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    NiCollisionObject* m_spCollisionObject_m_pObject;
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
    void* unk120;
    void* m_kChildren_m_pBase;
    void* unk130;
    void* unk138;
    BSMultiBound* multiBound;        // 140
    void* unk148;
    void* kPortalList_m_pkHead;
    void* kPortalList_m_pkTail;
    void* unk160;
    void* lOccluderList_m_pkHead;
    void* lOccluderList_m_pkTail;
    void* unk178;
    MultiBoundListNode* portals;     // 180
    void* kJoinedMultiBoundList_m_pkTail;
    uint32_t portalCount;            // 190
};

// src: RTTI (slot 69 of BSMultiBoundRoom's vtable) and a reasoned name. Tests the room's own bound, then each portal's
// bound, keeping the last non-zero answer and stopping once it is 1.
uint32_t TestRoomSlot42(BSMultiBoundRoom* room, void* aTargetBound)
{
    uint32_t result = room->multiBound->shape->TestSlot42(aTargetBound);
    if (result != 1 && room->portalCount != 0) {
        MultiBoundListNode* node = room->portals;
        do {
            if (!node) {
                break;
            }
            BSMultiBound* portal = GetNextBound(node);
            uint32_t portalResult = portal->shape->TestSlot42(aTargetBound);
            if (portalResult != 0) {
                result = portalResult;
            }
        } while (result != 1);
    }
    return result;
}
}   // namespace ns_BSMultiBoundRoom_CheckBound_BSMultiBound

// @f4 0x141cab070  bsmain/BSMultiBoundRoom.cpp:257
namespace ns_BSMultiBoundRoom_UpdateWorldBound {
// src: PC_PDB_2019 0x141cab070

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    float x, y, z;
};
extern "C" const NiPoint3 NiPoint3_ZERO;
class NiBound
{
public:
    NiBound() : m_kCenter(NiPoint3_ZERO), m_iRadiusAsInt(0) {}
    void Set(const NiPoint3& center, float radius)
    {
        m_kCenter = center;
        m_fRadius = radius;
    }
    void Merge(const NiBound*);
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};
class BSMultiBoundShape
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual void QType();
    virtual void QMultiBoundRadius();
    virtual void Slot42();
    virtual void Slot43();
    virtual void WithinFrustum();
    virtual void CompletelyWithinFrustum();
    virtual bool GetNiBound(NiBound*);
};
class BSMultiBound
{
public:
    unsigned char prefix[0x18];
    NiPointer<BSMultiBoundShape> spShape;
};
class NiAVObject
{
public:
    virtual void UpdateWorldBound();
    unsigned char beforeBound[0xa8];
    NiBound worldBound;
    unsigned char remaining[0x60];
};
template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* data;
    unsigned short capacity, freeIndex, size, growth;
    T& operator[](unsigned int i) const { return data[i]; }
};
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > children;
    unsigned char nodeTail[8];
};
class BSMultiBoundNode : public NiNode
{
public:
    NiPointer<BSMultiBound> spMultiBound;
    unsigned char boundTail[8];
};
template<class T> class NiTPointerList
{
public:
    struct Item { Item* next; Item* prev; T element; };
    Item* head;
    Item* tail;
    unsigned int size;
    T& GetNext(Item*& pos) const
    {
        T& value = pos->element;
        pos = pos->next;
        return value;
    }
};
class BSMultiBoundRoom : public BSMultiBoundNode
{
public:
    virtual void UpdateWorldBound();
    NiTPointerList<BSPortal*> kPortalList;
    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<NiPointer<BSMultiBound> > kJoinedMultiBoundList;
    BSTArray<BSLight*,BSTArrayHeapAllocator> kLights;
};
static_assert(sizeof(BSMultiBoundRoom) == 0x1b0, "BSMultiBoundRoom layout");
void BSMultiBoundRoom::UpdateWorldBound()
{
    if (spMultiBound && spMultiBound->spShape)
    {
        spMultiBound->spShape->GetNiBound(&worldBound);
        if (kJoinedMultiBoundList.size)
        {
            NiTPointerList<NiPointer<BSMultiBound> >::Item* pos = kJoinedMultiBoundList.head;
            while (pos)
            {
                NiPointer<BSMultiBound>& joined = kJoinedMultiBoundList.GetNext(pos);
                BSMultiBoundShape* shape = joined->spShape;
                NiBound kjbound;
                shape->GetNiBound(&kjbound);
                worldBound.Merge(&kjbound);
            }
        }
        return;
    }

    unsigned int count = children.freeIndex;
    worldBound.m_iRadiusAsInt = 0;
    unsigned int i = 0;
    for (; i < count; ++i)
    {
        NiAVObject* child = children[i];
        if (child && child->worldBound.m_iRadiusAsInt)
        {
            worldBound.Set(child->worldBound.m_kCenter, child->worldBound.m_fRadius);
            ++i;
            break;
        }
    }
    for (; i < count; ++i)
    {
        NiAVObject* child = children[i];
        if (child && child->worldBound.m_iRadiusAsInt)
            worldBound.Merge(&child->worldBound);
    }
}
}   // namespace ns_BSMultiBoundRoom_UpdateWorldBound

// @f4 0x141cab220  bsmain/BSMultiBoundRoom.cpp:337
void NiNode_UpdateDownwardPass();

void BSMultiBoundRoom_UpdateDownwardPass(void)
{
    NiNode_UpdateDownwardPass();
    return;
}

// @f4 0x141cab230  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSLight_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSLight_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141cab2e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSLight_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_BSLight_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_dtor

// @f4 0x141cab350
namespace ns_NiTPointerList_BSOcclusionShape_dtor {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode
{
    ListNode* next;
    void* data;
    ListNode* link;
};

struct NodeAllocator;

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

struct NodeList
{
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

void NiTPointerList_BSOcclusionShape_dtor(NodeList* list)
{
    ListNode* node = list->head;
    while (node)
    {
        ListNode* cur = node;
        node = node->next;
        cur->link = 0;
        BSPointerAllocator_Deallocate(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace ns_NiTPointerList_BSOcclusionShape_dtor

// @f4 0x141cab3b0
namespace ns_NiTPointerList_BSPortal_dtor {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode
{
    ListNode* next;
    void* data;
    ListNode* link;
};

struct NodeAllocator;

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

struct NodeList
{
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

void NiTPointerList_BSPortal_dtor(NodeList* list)
{
    ListNode* node = list->head;
    while (node)
    {
        ListNode* cur = node;
        node = node->next;
        cur->link = 0;
        BSPointerAllocator_Deallocate(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace ns_NiTPointerList_BSPortal_dtor

// @f4 0x141cab420  gamebryo/corelibs/nimain/nitpointerlistbase.inl:33
namespace ns_NiTPointerListBase_dtor_BSOcclusionShape {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode
{
    ListNode* next;
    void* data;
    ListNode* link;
};

struct NodeAllocator;

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

struct NodeList
{
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

void NiTPointerListBase_dtor_BSOcclusionShape(NodeList* list)
{
    ListNode* node = list->head;
    while (node)
    {
        ListNode* cur = node;
        node = node->next;
        cur->link = 0;
        BSPointerAllocator_Deallocate(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace ns_NiTPointerListBase_dtor_BSOcclusionShape

// @f4 0x141cab480  gamebryo/corelibs/nimain/nitpointerlistbase.inl:33
namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_dtor {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode
{
    ListNode* next;
    void* data;
    ListNode* link;
};

struct NodeAllocator;

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

struct NodeList
{
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

void NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_dtor(NodeList* list)
{
    ListNode* node = list->head;
    while (node)
    {
        ListNode* cur = node;
        node = node->next;
        cur->link = 0;
        BSPointerAllocator_Deallocate(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_dtor

// @f4 0x141cab4f0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundRoom_dtor(void*, int);

void* BSMultiBoundRoom_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSMultiBoundRoom_dtor(apArg1, apArg2);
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

// @f4 0x141cab580  gamebryo/corelibs/nimain/nitpointerlistbase.inl:220
namespace ns_NiTPointerListBase_AddTail_BSOcclusionShape {
extern "C" void* BSPointerAllocator_Allocate(void* self);

struct List {
    void* head;
    void* tail;
    uint32_t count;
    uint32_t pad14;
};

struct Node {
    Node* next;
    Node* prev;
    void* value;
};

extern "C" void NiTPointerListBase_AddTail_BSOcclusionShape(List* self, void** element)
{
    Node* node = static_cast<Node*>(BSPointerAllocator_Allocate(reinterpret_cast<uint8_t*>(self) + 0x10));
    node->value = *element;
    node->next = nullptr;
    node->prev = static_cast<Node*>(self->tail);
    if (self->tail != nullptr) {
        static_cast<Node*>(self->tail)->next = node;
    } else {
        self->head = node;
    }
    self->count++;
    self->tail = node;
}
}   // namespace ns_NiTPointerListBase_AddTail_BSOcclusionShape

// @f4 0x141cab5e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_Clear {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLightPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_Clear

// @f4 0x141cab610  gamebryo/corelibs/nimain/nitpointerlistbase.inl:50
namespace ns_NiTPointerListBase_DeleteItem_BSMultiBound {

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

// An entry handed to the owner: a reference-counted pointer at +0x10.
struct ListEntry
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_object10;  // 10
};

// The owner's member at +0x10 that takes the entry (BSPointerAllocator_Deallocate).
struct EntryList
{
	void* m_head;  // 00

	void BSPointerAllocator_Deallocate(ListEntry* a_entry);
};

struct EntryListOwner
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	EntryList m_list;  // 10

	void NiTPointerListBase_DeleteItem_BSMultiBound(ListEntry* a_entry);
};

// Drops the entry's pointer at +0x10 (set to null, the old object released), then hands the entry to the list at
// +0x10.
void EntryListOwner::NiTPointerListBase_DeleteItem_BSMultiBound(ListEntry* pkItem)
{
	NiRefObject* old = pkItem->m_object10.m_object;
	if (old) {
		pkItem->m_object10.m_object = 0;
		old->DecRefCount();
	}
	m_list.BSPointerAllocator_Deallocate(pkItem);
}
}   // namespace ns_NiTPointerListBase_DeleteItem_BSMultiBound

// @f4 0x141cab6a0  bsmain/BSMultiBoundRoom.h:43
namespace ns_BSMultiBoundRoom_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSMultiBoundRoom_ms_RTTI;

class BSMultiBoundRoom {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundRoom::GetRTTI() const
{
    return &BSMultiBoundRoom_ms_RTTI;
}
}   // namespace ns_BSMultiBoundRoom_GetRTTI

// @f4 0x141cab6b0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:43
namespace ns_NiTPointerListBase_NewItem_BSOcclusionShape {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerListBase_NewItem_BSOcclusionShape(Object* apArg1)
{
    BSPointerAllocator_Allocate(&apArg1->m10);
}
}   // namespace ns_NiTPointerListBase_NewItem_BSOcclusionShape

// @f4 0x141cab6c0  bsmain/BSCullingProcess.h:425
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* BSCullingProcess_QCompoundFrustum(Obj* self) { return self->m_value; }

// @f4 0x141cab6d0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:323
namespace ns_NiTPointerListBase_Remove_BSOcclusionShape {
class BSOcclusionShape;

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class T> class NiTPointerAllocator {};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T Remove(const T& element);
    T RemovePos(NiTListIterator& kPos);

    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }
    NiTListIterator FindPos(const T& element, NiTListIterator kStart = 0) const
    {
        if (kStart == 0)
            kStart = GetHeadPos();
        while (kStart)
        {
            NiTListIterator kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }

    NiTListItem<T>* m_pkHead;
};

typedef NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape*> ShapeList;

// src: PC_PDB_2019 0x141cab6d0
template <>
BSOcclusionShape* ShapeList::Remove(BSOcclusionShape* const& element)
{
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : element;
}
}   // namespace ns_NiTPointerListBase_Remove_BSOcclusionShape

// @f4 0x141cab720  gamebryo/corelibs/nimain/nitpointerlistbase.inl:16
namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemoveAll {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode
{
    ListNode* next;
    void* data;
    ListNode* link;
};

struct NodeAllocator;

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

struct NodeList
{
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

void NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemoveAll(NodeList* list)
{
    ListNode* node = list->head;
    while (node)
    {
        ListNode* cur = node;
        node = node->next;
        cur->link = 0;
        BSPointerAllocator_Deallocate(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemoveAll

// @f4 0x141cab780  gamebryo/corelibs/nimain/nitpointerlistbase.inl:16
namespace ns_NiTPointerListBase_RemoveAll_BSMultiBound {

struct NiTListItem
{
    NiTListItem* m_pkNext;    // +0x00
    NiTListItem* m_pkPrev;    // +0x08
    NiRefObject* m_spObject;  // +0x10
};

// Node storage of the list.
struct NiTListPool
{
    uint32_t m_uiCount;   // +0x00
};

struct NiTList
{
    NiTListItem* m_pkFirst;   // +0x00
    NiTListItem* m_pkLast;    // +0x08
    NiTListPool m_kPool;      // +0x10
};

extern void BSPointerAllocator_Deallocate(NiTListPool* pool, NiTListItem* item);

// src: reasoned name (list node storage)
void NiTPointerListBase_RemoveAll_BSMultiBound(NiTList* list)
{
    NiTListItem* next = list->m_pkFirst;
    while (next)
    {
        NiTListItem* item = next;
        next = next->m_pkNext;

        if (item->m_spObject)
        {
            NiRefObject* object = item->m_spObject;
            item->m_spObject = 0;
            object->DecRefCount();
        }

        BSPointerAllocator_Deallocate(&list->m_kPool, item);
    }

    list->m_kPool.m_uiCount = 0;
    list->m_pkFirst = 0;
    list->m_pkLast = 0;
}
}   // namespace ns_NiTPointerListBase_RemoveAll_BSMultiBound

// @f4 0x141cab7f0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:100
namespace ns_NiTPointerListBase_RemoveHead_BSOcclusionShape {
struct ListItem;

// Node of a doubly linked pointer list (NiTPointerList layout).
struct ListNode
{
    ListNode* next;
    ListNode* prev;  // 0x08
    ListItem* item;  // 0x10
};

// The list's node allocator; the element count is its first field.
struct NodeAllocator
{
    uint32_t count;
};

// Doubly linked list of item pointers.
struct PointerList
{
    ListNode* head;
    ListNode* tail;           // 0x08
    NodeAllocator allocator;  // 0x10

    ListItem* NiTPointerListBase_RemoveHead_BSOcclusionShape();
};

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

// Unlinks the first node, returns it to the allocator and hands back its item.
ListItem* PointerList::NiTPointerListBase_RemoveHead_BSOcclusionShape()
{
    ListNode* node = head;
    head = node->next;
    if (head)
        head->prev = 0;
    else
        tail = 0;
    ListItem* item = node->item;
    node->item = 0;
    BSPointerAllocator_Deallocate(&allocator, node);
    --allocator.count;
    return item;
}
}   // namespace ns_NiTPointerListBase_RemoveHead_BSOcclusionShape

// @f4 0x141cab840  gamebryo/corelibs/nimain/nitpointerlistbase.inl:148
namespace ns_NiTPointerListBase_RemovePos_BSOcclusionShape {

typedef void* NiTListIterator;

class BSPointerAllocator
{
public:
    void Deallocate(void* apMemory);

    uint32_t m_uiCount;     // 0x00 (list count lives in the allocator base)
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T RemovePos(NiTListIterator& kPos);

    NiTListItem<T>* m_pkHead;       // 0x00
    NiTListItem<T>* m_pkTail;       // 0x08
    TheAllocator m_kAllocator;      // 0x10

    void FreeNode(NiTListItem<T>* pkNode)
    {
        pkNode->m_element = 0;
        m_kAllocator.Deallocate(pkNode);
        --m_kAllocator.m_uiCount;
    }

    T RemoveHead()
    {
        NiTListItem<T>* pkNode = m_pkHead;
        m_pkHead = pkNode->m_pkNext;
        if (m_pkHead)
            m_pkHead->m_pkPrev = 0;
        else
            m_pkTail = 0;
        T element = pkNode->m_element;
        FreeNode(pkNode);
        return element;
    }

    T RemoveTail()
    {
        NiTListItem<T>* pkNode = m_pkTail;
        m_pkTail = pkNode->m_pkPrev;
        if (m_pkTail)
            m_pkTail->m_pkNext = 0;
        else
            m_pkHead = 0;
        T element = pkNode->m_element;
        FreeNode(pkNode);
        return element;
    }
};

// src: PC_PDB_2019 0x141cab840
template <>
BSOcclusionShape* NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape*>::RemovePos(NiTListIterator& kPos)
{
    NiTListItem<BSOcclusionShape*>* pkPos = (NiTListItem<BSOcclusionShape*>*)kPos;
    if (pkPos == m_pkHead)
    {
        kPos = pkPos->m_pkNext;
        return RemoveHead();
    }
    if (pkPos == m_pkTail)
    {
        kPos = 0;
        return RemoveTail();
    }
    NiTListItem<BSOcclusionShape*>* pkPrev = pkPos->m_pkPrev;
    NiTListItem<BSOcclusionShape*>* pkNext = pkPos->m_pkNext;
    kPos = pkNext;
    if (pkPrev)
        pkPrev->m_pkNext = pkNext;
    if (pkNext)
        pkNext->m_pkPrev = pkPrev;
    BSOcclusionShape* element = pkPos->m_element;
    FreeNode(pkPos);
    return element;
}
}   // namespace ns_NiTPointerListBase_RemovePos_BSOcclusionShape

// @f4 0x141cab910  gamebryo/corelibs/nimain/nitpointerlistbase.inl:124
namespace ns_NiTPointerListBase_RemoveTail_BSOcclusionShape {
struct Node
{
    Node* next;
    Node* prev;
    void* value;
};

struct List
{
    Node* first;
    Node* last;
    uint32_t count;
};

void BSPointerAllocator_Deallocate(uint32_t* count, Node* node);

void* NiTPointerListBase_RemoveTail_BSOcclusionShape(List* list)
{
    Node* node = list->last;
    Node* prev = node->prev;
    list->last = prev;
    if (prev)
        prev->next = nullptr;
    else
        list->first = nullptr;
    void* value = node->value;
    node->value = nullptr;
    BSPointerAllocator_Deallocate(&list->count, node);
    --list->count;
    return value;
}
}   // namespace ns_NiTPointerListBase_RemoveTail_BSOcclusionShape

// @f4 0x142af4600  bsmain/BSMultiBoundRoom.cpp:27
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundRoom_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundRoom type by name.  src: STRING "BSMultiBoundRoom"
void init_BSMultiBoundRoom_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundRoom_ms_RTTI, "BSMultiBoundRoom", &NiObject_ms_RTTI);
}
