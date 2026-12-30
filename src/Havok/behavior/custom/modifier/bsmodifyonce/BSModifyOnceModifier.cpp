// Functions of Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x141f6f2c0  Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier.cpp:27
namespace ns_BSModifyOnceModifier_ctor {
// BSModifyOnceModifier vtable.  src: RTTI (??_7BSModifyOnceModifier@@6B@)
extern "C" char BSModifyOnceModifier_vftable[];

// The base node constructor.  src: traced callee
extern "C" void hkbNode_ctor_hkbNodeType(void* self, uint32_t uArg);

// The modifier that runs its change only once.  src: RTTI (BSModifyOnceModifier)
class hkbModifier;
struct BSModifyOnceModifier {
    void* m_pVTable;          // +0x00
    uint8_t m_pad08[0x28];
    uint64_t m_uFlags30;      // +0x30
    uint8_t m_pad38[0x18];
    uint8_t m_ucField50;      // +0x50
    uint8_t m_pad51[0x0f];
    hkbModifier* m_pField60;         // +0x60
    uint8_t m_pad68[0x08];
    hkbModifier* m_pField70;         // +0x70
};

// Initialises the modifier.  src: RTTI (BSModifyOnceModifier)
BSModifyOnceModifier* BSModifyOnceModifier_ctor(BSModifyOnceModifier* self)
{
    hkbNode_ctor_hkbNodeType(self, 0x75);

    uint8_t* pucField50 = &self->m_ucField50;
    *pucField50 = 1;

    self->m_pVTable = BSModifyOnceModifier_vftable;
    self->m_pField60 = 0;
    self->m_pField70 = 0;
    self->m_uFlags30 |= 3;
    return self;
}
}   // namespace ns_BSModifyOnceModifier_ctor

// @f4 0x141f6f300  Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier.cpp:35
namespace ns_BSModifyOnceModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (??_7BSModifyOnceModifier@@6B@ at BSModifyOnceModifier_vftable, the vtable installed here).
extern const void* const BSModifyOnceModifier_vftable;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct hkFinishLoadedObjectFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void hkbNode_ctor_hkFinishLoadedObjectFlag(HavokModifierBase* a_modifier, hkFinishLoadedObjectFlag a_flag);

// BSModifyOnceModifier: the modifier with nothing of its own touched here.
struct BSModifyOnceModifier : HavokModifierBase
{
	BSModifyOnceModifier* BSModifyOnceModifier_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag a_flag);
};

// The finish-loading constructor: builds the base, sets two flag bits, installs this class's vtable and, when
// finishing, writes the node type.
BSModifyOnceModifier* BSModifyOnceModifier::BSModifyOnceModifier_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag)
{
	hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag);
	m_flags |= 3;
	m_vtable = &BSModifyOnceModifier_vftable;
	if (flag.m_finishing)
		m_type = 0x75;
	return this;
}
}   // namespace ns_BSModifyOnceModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f6f340  Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier.cpp:56
namespace ns_BSModifyOnceModifier_dtor {
// A reference-counted engine object with a type tag.  src: reasoned name
struct hkbModifier {
    void** vtable;      // +0x00
    char pad08[0x3a];
    uint8_t m_cloneState;       // +0x42
};

// The modifier that runs its change only once.  src: RTTI (BSModifyOnceModifier)
struct BSModifyOnceModifier {
    void** vtable;      // +0x00
    char pad08[0x58];
    hkbModifier* first;   // +0x60
    char pad68[0x08];
    hkbModifier* second;  // +0x70
};

// BSModifyOnceModifier vtable.  src: RTTI
extern "C" void* BSModifyOnceModifier_vftable[];

typedef void (*DeleteObject)(hkbModifier* object, uint32_t flags);

void hkbNode_dtor(void* self);

// Releases the objects the modifier owns, then destroys the node base.  src: reasoned name
void BSModifyOnceModifier_dtor(BSModifyOnceModifier* self)
{
    *(void**)self = BSModifyOnceModifier_vftable;

    hkbModifier* object = self->first;
    if (object != NULL && object->m_cloneState == 2)
        ((DeleteObject)object->vtable[0])(object, 1);

    object = self->second;
    if (object != NULL && object->m_cloneState == 2)
        ((DeleteObject)object->vtable[0])(object, 1);

    hkbNode_dtor(self);
}
}   // namespace ns_BSModifyOnceModifier_dtor

// @f4 0x141f6f3a0  Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier.cpp:67
namespace ns_BSModifyOnceModifier_activate {
class hkbBehaviorGraph;
class hkbCharacterSetup;
class hkbNode;

class hkbCharacter {
public:
  char m_state[0x78];
  hkbCharacterSetup *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
  hkbBehaviorGraph *getBehavior() const throw() { return m_behaviorGraph; }
};

class hkbContext {
public:
  hkbBehaviorGraph *getRootBehavior() const throw() { return m_rootBehavior != 0 ? m_rootBehavior : m_character->getBehavior(); }
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  mutable hkbBehaviorGraph *m_behavior;
};

struct hkbSyncVariableSetup {
  void setRootBehavior(hkbBehaviorGraph &rootBehavior) throw();
  void setCharacterSetup(const hkbCharacterSetup &characterSetup) throw();
  void setCurrentBehavior(hkbBehaviorGraph &currentBehavior) throw();
  char m_data[0x50];
};

struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
  __forceinline void *__cdecl operator new(hk_size_t nbytes) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbNodeInfo(hkbNode *nodeClone) throw() {
    m_nodeTemplate = 0;
    m_nodeClone = nodeClone;
    m_behavior = 0;
    m_rootwardmostParentClone = 0;
    m_parentClone = 0;
    m_index = -1;
    m_numParents = 0;
    m_countParents = 0;
    m_flags = FLAG_NONE;
  }
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
  hkbNode *m_rootwardmostParentClone;
  hkbNode *m_parentClone;
  hkArray<hkbNodeChildInfo> m_activeChildren;
  hkInt16 m_index;
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags { FLAG_NONE = 0, FLAG_HAS_ACTIVATE_BEEN_CALLED = 1 << 4 };
  hkFlags<Flags, hkInt8> m_flags;
  void setHasActivateBeenCalled() throw() { m_flags.orWith(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
};

class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup, hkbBehaviorGraph &rootBehavior, bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
  hkbVariableBindingSet* m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
  virtual void activate(const hkbContext &context);
  virtual void update(const hkbContext &context, hkReal timestep);
  virtual void handleEvent(const hkbContext &);
  virtual void deactivate(const hkbContext &context);
  __forceinline hkbNodeInfo &createAndAccessNodeInfo() throw() {
    if (m_nodeInfo == 0)
      m_nodeInfo = new hkbNodeInfo(this);
    return *m_nodeInfo;
  }
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};

class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  hkBool m_padModifier[3];
};

class hkbModifierUtils {
public:
  static void update(const hkbContext &context, hkbModifier &modifier, float timestep, hkbSyncVariableSetup &syncVariableSetup) throw();
};

class BSModifyOnceModifier : public hkbModifier {
public:
  virtual void activate(const hkbContext &arContext);
  char m_pad[0x60 - 0x58];
  hkbModifier *m_pOnActivateModifier;
  void *m_gap;
  hkbModifier *m_pOnDeactivateModifier;
};

// src: PC_PDB_2019 0x141f6f3a0
void BSModifyOnceModifier::activate(const hkbContext &arContext) {
  if (m_enable && m_pOnActivateModifier && arContext.getRootBehavior() && arContext.m_behavior && arContext.m_character->m_setup) {
    hkbSyncVariableSetup syncVariableSetup;
    syncVariableSetup.setRootBehavior(*arContext.getRootBehavior());
    syncVariableSetup.setCharacterSetup(*arContext.m_character->m_setup);
    syncVariableSetup.setCurrentBehavior(*arContext.m_behavior);
    const hkBool bHasBindings = (m_pOnActivateModifier->copyVariablesToMembers(syncVariableSetup, *arContext.getRootBehavior(), false) != 0);
    m_pOnActivateModifier->activate(arContext);
    m_pOnActivateModifier->createAndAccessNodeInfo().setHasActivateBeenCalled();
    hkbModifierUtils::update(arContext, *m_pOnActivateModifier, 0.0f, syncVariableSetup);
    m_pOnActivateModifier->deactivate(arContext);
    if (bHasBindings)
      m_pOnActivateModifier->copyVariablesToMembers(syncVariableSetup, *arContext.getRootBehavior(), true);
  }
}
}   // namespace ns_BSModifyOnceModifier_activate

// @f4 0x141f6f560  Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier.cpp:95
namespace ns_BSModifyOnceModifier_deactivate {
class hkbBehaviorGraph;
class hkbCharacterSetup;
class hkbNode;

class hkbCharacter {
public:
  char m_state[0x78];
  hkbCharacterSetup *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
  hkbBehaviorGraph *getBehavior() const throw() { return m_behaviorGraph; }
};

class hkbContext {
public:
  hkbBehaviorGraph *getRootBehavior() const throw() { return m_rootBehavior != 0 ? m_rootBehavior : m_character->getBehavior(); }
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  mutable hkbBehaviorGraph *m_behavior;
};

struct hkbSyncVariableSetup {
  void setRootBehavior(hkbBehaviorGraph &rootBehavior) throw();
  void setCharacterSetup(const hkbCharacterSetup &characterSetup) throw();
  void setCurrentBehavior(hkbBehaviorGraph &currentBehavior) throw();
  char m_data[0x50];
};

struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
  __forceinline void *__cdecl operator new(hk_size_t nbytes) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbNodeInfo(hkbNode *nodeClone) throw() {
    m_nodeTemplate = 0;
    m_nodeClone = nodeClone;
    m_behavior = 0;
    m_rootwardmostParentClone = 0;
    m_parentClone = 0;
    m_index = -1;
    m_numParents = 0;
    m_countParents = 0;
    m_flags = FLAG_NONE;
  }
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
  hkbNode *m_rootwardmostParentClone;
  hkbNode *m_parentClone;
  hkArray<hkbNodeChildInfo> m_activeChildren;
  hkInt16 m_index;
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags { FLAG_NONE = 0, FLAG_HAS_ACTIVATE_BEEN_CALLED = 1 << 4 };
  hkFlags<Flags, hkInt8> m_flags;
  void setHasActivateBeenCalled() throw() { m_flags.orWith(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
};

class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup, hkbBehaviorGraph &rootBehavior, bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
  hkbVariableBindingSet* m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
  virtual void activate(const hkbContext &context);
  virtual void update(const hkbContext &context, hkReal timestep);
  virtual void handleEvent(const hkbContext &);
  virtual void deactivate(const hkbContext &context);
  __forceinline hkbNodeInfo &createAndAccessNodeInfo() throw() {
    if (m_nodeInfo == 0)
      m_nodeInfo = new hkbNodeInfo(this);
    return *m_nodeInfo;
  }
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};

class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  hkBool m_padModifier[3];
};

class hkbModifierUtils {
public:
  static void update(const hkbContext &context, hkbModifier &modifier, float timestep, hkbSyncVariableSetup &syncVariableSetup) throw();
};

class BSModifyOnceModifier : public hkbModifier {
public:
  virtual void deactivate(const hkbContext &arContext);
  char m_pad[0x60 - 0x58];
  hkbModifier *m_pOnActivateModifier;
  void *m_gap;
  hkbModifier *m_pOnDeactivateModifier;
};

// src: PC_PDB_2019 0x141f6f560
void BSModifyOnceModifier::deactivate(const hkbContext &arContext) {
  if (m_pOnDeactivateModifier && arContext.getRootBehavior() && arContext.m_behavior && arContext.m_character->m_setup) {
    hkbSyncVariableSetup syncVariableSetup;
    syncVariableSetup.setRootBehavior(*arContext.getRootBehavior());
    syncVariableSetup.setCharacterSetup(*arContext.m_character->m_setup);
    syncVariableSetup.setCurrentBehavior(*arContext.m_behavior);
    const hkBool bHasBindings = (m_pOnDeactivateModifier->copyVariablesToMembers(syncVariableSetup, *arContext.getRootBehavior(), false) != 0);
    m_pOnDeactivateModifier->activate(arContext);
    m_pOnDeactivateModifier->createAndAccessNodeInfo().setHasActivateBeenCalled();
    hkbModifierUtils::update(arContext, *m_pOnDeactivateModifier, 0.0f, syncVariableSetup);
    m_pOnDeactivateModifier->deactivate(arContext);
    if (bHasBindings)
      m_pOnDeactivateModifier->copyVariablesToMembers(syncVariableSetup, *arContext.getRootBehavior(), true);
  }
}
}   // namespace ns_BSModifyOnceModifier_deactivate

// @f4 0x141f6f710  Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier.cpp:123
namespace ns_BSModifyOnceModifier_precompute {
class BSModifyOnceModifier;

struct hkbNode {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Run(void* context);
};

// src: RTTI (slot 14 of BSModifyOnceModifier's vtable); the function's name is not known. Passes the call on to both
// child modifiers (+0x60 and +0x70) that are set.
void BSModifyOnceModifier_precompute(BSModifyOnceModifier* object, void* arContext)
{
    char* bytes = reinterpret_cast<char*>(object);
    hkbNode* first = *reinterpret_cast<hkbNode**>(bytes + 0x60);
    if (first) {
        first->Run(arContext);
    }
    hkbNode* second = *reinterpret_cast<hkbNode**>(bytes + 0x70);
    if (second) {
        second->Run(arContext);
    }
}
}   // namespace ns_BSModifyOnceModifier_precompute

// @f4 0x141f6f760  Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier.cpp:133
namespace ns_BSModifyOnceModifier_cloneNode {
class hkMemoryAllocator {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t blockAlloc(uint32_t) = 0;
};
uint64_t BSModifyOnceModifier_ctor_hkbBehaviorGraph(uint64_t, uint64_t, uint64_t);

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint64_t BSModifyOnceModifier_cloneNode(uint64_t self, uint64_t arRootBehavior)
{
    const uint32_t value1 = hkMemoryRouter_s_memoryRouter;
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<hkMemoryAllocator*>(value3)->blockAlloc(0x80);
    if (!(callResult2 == 0)) {
        return BSModifyOnceModifier_ctor_hkbBehaviorGraph(callResult2, self, arRootBehavior);
    }
    return callResult2;
}
}   // namespace ns_BSModifyOnceModifier_cloneNode

// @f4 0x141f6f7c0  Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier.cpp:141
extern "C" void hkStringPtr_operator_assign_char(void* self, const char* message);
extern "C" const char str_Need_to_provide_a_activate_or_deactivate[];

struct BSModifyOnceModifier_isValid_Struct {
    uint8_t unk00[0x60];
    void* activateModifier;
    uint8_t unk68[0x8];
    void* deactivateModifier;
};

extern "C" bool BSModifyOnceModifier_isValid(BSModifyOnceModifier_isValid_Struct* self, void* unused, void* logTarget)
{
    if (self->activateModifier == nullptr && self->deactivateModifier == nullptr) {
        hkStringPtr_operator_assign_char(logTarget, str_Need_to_provide_a_activate_or_deactivate);
    }
    if (self->activateModifier == nullptr && self->deactivateModifier == nullptr) {
        return false;
    }
    return true;
}

// @f4 0x141f6f810  Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier.cpp:153
class BSModifyOnceModifier;

// src: RTTI (slot 11 of BSModifyOnceModifier's vtable); the function's name is not known. Returns 2 unless the
// modifier's state (+0x42) is 2 or bit 0 of the flags is set; then 0.
int BSModifyOnceModifier_getMaxNumChildren(BSModifyOnceModifier* object, uint8_t flags)
{
    if (reinterpret_cast<const char*>(object)[0x42] == 2 || (flags & 1)) {
        return 0;
    }
    return 2;
}

// @f4 0x141f6f830  Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier.cpp:162
namespace ns_BSModifyOnceModifier_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
  char m_nodePad[0x32];
  char m_enable;
  char m_modPad[0x1d];
};
class hkbModifier : public hkbNode {};
class BSModifyOnceModifier : public hkbModifier {
public:
  hkbModifier *m_pOnActivateModifier;
  void *m_gap;
  hkbModifier *m_pOnDeactivateModifier;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141f6f830
void BSModifyOnceModifier::getChildren(int flags, ChildrenInfo &childrenInfo) {
  if (m_enable == 2 || (flags & 1)) {
    childrenInfo.m_childInfos.setSize(0);
    return;
  }
  if (m_pOnActivateModifier)
    childrenInfo.m_childInfos.expandOne().m_node = m_pOnActivateModifier;
  if (m_pOnDeactivateModifier)
    childrenInfo.m_childInfos.expandOne().m_node = m_pOnDeactivateModifier;
}
}   // namespace ns_BSModifyOnceModifier_getChildren

// @f4 0x141f6f9c0  Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier.cpp:51
namespace ns_BSModifyOnceModifier_ctor_hkbBehaviorGraph {
struct BSModifyOnceModifier;
struct Arg1;
class hkbModifier;
class hkbNode;

struct BSModifyOnceModifier
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 m_userData;
	char pad38[0x18];
	unsigned char m_enable;
	char pad51[0xf];
	unsigned __int64 m_pOnActivateModifier;
	char pad68[0x8];
	unsigned __int64 m_pOnDeactivateModifier;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0xf];
	hkbModifier* p60;
	char pad68[0x8];
	hkbNode* p70;
};

class hkbModifier
{

public:
	virtual void V0();
	virtual void V1();
	virtual void getClassType();
	virtual void deleteThisReferencedObject();
	virtual void collectBindables();
	virtual void copyVariablesToMembers();
	virtual void copyVariableToEnable();
	virtual void activate();
	virtual void update();
	virtual void handleEvent();
	virtual void deactivate();
	virtual void getMaxNumChildren();
	virtual void getChildren();
	virtual void isValid();
	virtual void precompute();
	virtual unsigned __int64 cloneNode(unsigned __int64);
};

class hkbNode
{

public:
	virtual void V0();
	virtual void V1();
	virtual void getClassType();
	virtual void deleteThisReferencedObject();
	virtual void collectBindables();
	virtual void copyVariablesToMembers();
	virtual void copyVariableToEnable();
	virtual void activate();
	virtual void update();
	virtual void handleEvent();
	virtual void deactivate();
	virtual void getMaxNumChildren();
	virtual void getChildren();
	virtual void isValid();
	virtual void precompute();
	virtual unsigned __int64 cloneNode(unsigned __int64);
};

extern void* hkbModifier_vftable[];
extern void* BSModifyOnceModifier_vftable[];
void hkbNode_ctor();

BSModifyOnceModifier* BSModifyOnceModifier_ctor_hkbBehaviorGraph(BSModifyOnceModifier* apThis, Arg1* arToCopy, unsigned __int64 arRootBehavior)
{
	hkbNode_ctor();
	apThis->pVtable = hkbModifier_vftable;
	apThis->m_enable = (unsigned char)arToCopy->u50;
	apThis->pVtable = BSModifyOnceModifier_vftable;
	hkbModifier* p602 = arToCopy->p60;
	unsigned __int64 v1;
	if (p602)
	{
	unsigned __int64 r1 = p602->cloneNode(arRootBehavior);
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	apThis->m_pOnActivateModifier = v1;
	hkbNode* p702 = arToCopy->p70;
	unsigned __int64 v3;
	v3 = 0;
	if (p702)
	{
	unsigned __int64 r2 = p702->cloneNode(arRootBehavior);
	v3 = r2;
	}
	apThis->m_userData = apThis->m_userData | 3;
	apThis->m_pOnDeactivateModifier = v3;
	return apThis;
}
}   // namespace ns_BSModifyOnceModifier_ctor_hkbBehaviorGraph

// @f4 0x141f6fa50  Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier.h:29
namespace ns_BSModifyOnceModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSModifyOnceModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSModifyOnceModifier_operator_new

// @f4 0x141f6fa80  Havok/behavior/custom/modifier/bsmodifyonce/BSModifyOnceModifier.h:29
namespace ns_BSModifyOnceModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSModifyOnceModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSModifyOnceModifier_operator_delete

// @f4 0x141f6faf0
namespace ns_BSModifyOnceModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkMemoryAllocator
{
    virtual void* BlockAlloc(int size);
    virtual void* BufferAlloc(int& size);
    virtual void BlockFree(void* memory, int size);
};

struct MemoryRouter
{
    hkMemoryAllocator* stack;
    hkMemoryAllocator* temp;
    hkMemoryAllocator* debug;
    hkMemoryAllocator* solver;
    void* frameState[7];
    hkMemoryAllocator* heap;
};

struct BSModifyOnceModifier
{
    void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;
    BSModifyOnceModifier* BSModifyOnceModifier_scalar_deleting_dtor(uint32_t flags);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
void BSModifyOnceModifier_dtor(BSModifyOnceModifier* object);

BSModifyOnceModifier* BSModifyOnceModifier::BSModifyOnceModifier_scalar_deleting_dtor(uint32_t flags)
{
    BSModifyOnceModifier_dtor(this);
    if (flags & 1)
    {
        const uint16_t allocation = allocationSize;
        int size = 0x80;
        if (allocation != 0xffff)
        {
            size = allocation;
        }
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->BlockFree(this, size);
    }
    return this;
}
}   // namespace ns_BSModifyOnceModifier_scalar_deleting_dtor
