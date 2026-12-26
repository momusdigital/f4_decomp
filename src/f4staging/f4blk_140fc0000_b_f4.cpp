// src/f4staging/f4blk_140fc0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x140fcb6d0
namespace f4m_140fcb6d0 {
class IntrusiveSharedObject : public NiRefObject {};

class NiAVObject : public IntrusiveSharedObject {};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apScene, const BSFixedString& aName, bool abTestScenegraph, bool abDefer);
};

class IntrusiveObjectPtr {
public:
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* apObject);
    IntrusiveSharedObject* pObject;
};

class BGSBodyPart {
public:
    char data[8];
    BSFixedString targetName;
};

class BGSBodyPartDefs {
public:
    enum LIMB_ENUM { LIMB_NONE = -1 };
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aType) const;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((newRefCount & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned refCount;
};

class TESForm {
public:
    virtual ~TESForm();
    char formData[0x12];
    unsigned char formType;
    char formData2[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void RefMethod1();
    virtual void RefMethod2();
    virtual void RefMethod3();
    virtual void RefMethod4();
    virtual void RefMethod5();
    virtual void RefMethod6();
    virtual void RefMethod7();
    virtual void RefMethod8();
    virtual void RefMethod9();
    virtual void RefMethod10();
    virtual void RefMethod11();
    virtual void RefMethod12();
    virtual void RefMethod13();
    virtual void RefMethod14();
    virtual void RefMethod15();
    virtual void RefMethod16();
    virtual void RefMethod17();
    virtual void RefMethod18();
    virtual void RefMethod19();
    virtual void RefMethod20();
    virtual void RefMethod21();
    virtual void RefMethod22();
    virtual void RefMethod23();
    virtual void RefMethod24();
    virtual void RefMethod25();
    virtual void RefMethod26();
    virtual void RefMethod27();
    virtual void RefMethod28();
    virtual void RefMethod29();
    virtual void RefMethod30();
    virtual void RefMethod31();
    virtual void RefMethod32();
    virtual void RefMethod33();
    virtual void RefMethod34();
    virtual void RefMethod35();
    virtual void RefMethod36();
    virtual void RefMethod37();
    virtual void RefMethod38();
    virtual void RefMethod39();
    virtual void RefMethod40();
    virtual void RefMethod41();
    virtual void RefMethod42();
    virtual void RefMethod43();
    virtual void RefMethod44();
    virtual void RefMethod45();
    virtual void RefMethod46();
    virtual void RefMethod47();
    virtual void RefMethod48();
    virtual void RefMethod49();
    virtual void RefMethod50();
    virtual void RefMethod51();
    virtual void RefMethod52();
    virtual void RefMethod53();
    virtual void RefMethod54();
    virtual void RefMethod55();
    virtual void RefMethod56();
    virtual void RefMethod57();
    virtual void RefMethod58();
    virtual void RefMethod59();
    virtual void RefMethod60();
    virtual void RefMethod61();
    virtual void RefMethod62();
    virtual void RefMethod63();
    virtual void RefMethod64();
    virtual void RefMethod65();
    virtual void RefMethod66();
    virtual void RefMethod67();
    virtual void RefMethod68();
    virtual void RefMethod69();
    virtual void RefMethod70();
    virtual void RefMethod71();
    virtual void RefMethod72();
    virtual void RefMethod73();
    virtual void RefMethod74();
    virtual void RefMethod75();
    virtual void RefMethod76();
    virtual void RefMethod77();
    virtual void RefMethod78();
    virtual void RefMethod79();
    virtual void RefMethod80();
    virtual void RefMethod81();
    virtual void RefMethod82();
    virtual void RefMethod83();
    virtual void RefMethod84();
    virtual void RefMethod85();
    virtual void RefMethod86();
    virtual void RefMethod87();
    virtual void RefMethod88();
    virtual void RefMethod89();
    virtual void RefMethod90();
    virtual void RefMethod91();
    virtual void RefMethod92();
    virtual void RefMethod93();
    virtual void RefMethod94();
    virtual void RefMethod95();
    virtual void RefMethod96();
    virtual void RefMethod97();
    virtual void RefMethod98();
    virtual void RefMethod99();
    virtual void RefMethod100();
    virtual void RefMethod101();
    virtual void RefMethod102();
    virtual void RefMethod103();
    virtual void RefMethod104();
    virtual void RefMethod105();
    virtual void RefMethod106();
    virtual void RefMethod107();
    virtual void RefMethod108();
    virtual void RefMethod109();
    virtual void RefMethod110();
    virtual void RefMethod111();
    virtual void RefMethod112();
    virtual void RefMethod113();
    virtual void RefMethod114();
    virtual void RefMethod115();
    virtual void RefMethod116();
    virtual void RefMethod117();
    virtual void RefMethod118();
    virtual void RefMethod119();
    virtual void RefMethod120();
    virtual void RefMethod121();
    virtual void RefMethod122();
    virtual void RefMethod123();
    virtual void RefMethod124();
    virtual void RefMethod125();
    virtual void RefMethod126();
    virtual void RefMethod127();
    virtual void RefMethod128();
    virtual void RefMethod129();
    virtual void RefMethod130();
    virtual void RefMethod131();
    virtual void RefMethod132();
    virtual void RefMethod133();
    virtual void RefMethod134();
    virtual void RefMethod135();
    virtual void RefMethod136();
    virtual void RefMethod137();
    virtual void RefMethod138();
    virtual void RefMethod139();
    virtual NiAVObject* Get3D() const;
    char refData[0x110 - 0x30];
};

class Actor : public TESObjectREFR {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry DAT_1438cd030[];

struct SmartPtr_14000ac90;
bool ResolveHandle_14000ac90(const unsigned*, SmartPtr_14000ac90&);
struct SmartPtr_14000ac90 {
    TESObjectREFR* p;
    __forceinline SmartPtr_14000ac90(unsigned ahHandle) : p(0) { ResolveHandle_14000ac90(&ahHandle, *this); }
    ~SmartPtr_14000ac90() { if (p) p->DecRefCount(); }
    void Set(TESObjectREFR* value) {
        TESObjectREFR* old = p;
        if (old != value) {
            if (value)
                value->IncRefCount();
            p = value;
            if (old)
                old->DecRefCount();
        }
    }
};

inline bool ResolveHandle_14000ac90(const unsigned* ahHandle, SmartPtr_14000ac90& out)
{
    if (*ahHandle) {
        unsigned index = *ahHandle & 0x1fffff;
        unsigned age = *ahHandle & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        out.Set(static_cast<TESObjectREFR*>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age || (out.p->refCount >> 11) != index)
            out.Set(0);
    } else
        out.Set(0);
    return out.p != 0;
}

class Projectile : public TESObjectREFR {
public:
    class Manager {
    public:
        void Add(Projectile* apProjectile);
    };
    virtual void ProjMethod141();
    virtual void ProjMethod142();
    virtual void ProjMethod143();
    virtual void ProjMethod144();
    virtual void ProjMethod145();
    virtual void ProjMethod146();
    virtual void ProjMethod147();
    virtual void ProjMethod148();
    virtual void ProjMethod149();
    virtual void ProjMethod150();
    virtual void ProjMethod151();
    virtual void ProjMethod152();
    virtual void ProjMethod153();
    virtual void ProjMethod154();
    virtual void ProjMethod155();
    virtual void ProjMethod156();
    virtual void ProjMethod157();
    virtual void ProjMethod158();
    virtual void ProjMethod159();
    virtual void ProjMethod160();
    virtual void ProjMethod161();
    virtual void ProjMethod162();
    virtual void ProjMethod163();
    virtual void ProjMethod164();
    virtual void ProjMethod165();
    virtual void ProjMethod166();
    virtual void ProjMethod167();
    virtual void ProjMethod168();
    virtual void ProjMethod169();
    virtual void ProjMethod170();
    virtual void ProjMethod171();
    virtual void ProjMethod172();
    virtual void ProjMethod173();
    virtual void ProjMethod174();
    virtual void ProjMethod175();
    virtual void ProjMethod176();
    virtual void ProjMethod177();
    virtual void ProjMethod178();
    virtual void ProjMethod179();
    virtual void ProjMethod180();
    virtual void ProjMethod181();
    virtual void ProjMethod182();
    virtual void ProjMethod183();
    virtual void ProjMethod184();
    virtual void ProjMethod185();
    virtual void ProjMethod186();
    virtual void ProjMethod187();
    virtual void ProjMethod188();
    virtual void ProjMethod189();
    virtual void ProjMethod190();
    virtual void ProjMethod191();
    virtual void ProjMethod192();
    virtual void ProjMethod193();
    virtual void ProjMethod194();
    virtual void ProjMethod195();
    virtual void ProjMethod196();
    virtual void ProjMethod197();
    virtual void ProjMethod198();
    virtual void ProjMethod199();
    virtual void ProjMethod200();
    virtual void ProjMethod201();
    virtual void ProjMethod202();
    virtual void ProjMethod203();
    virtual void ProjMethod204();
    virtual void ProjMethod205();
    virtual void ProjMethod206();
    virtual void ProjMethod207();
    virtual void ProjMethod208();
    virtual void ProjMethod209();
    virtual void ProjMethod210();
    virtual void ProjMethod211();
    virtual void ProjMethod212();
    virtual void ProjMethod213();
    virtual void ProjMethod214();
    virtual void ProjMethod215();
    virtual void ProjMethod216();
    virtual void ProjMethod217();
    virtual void ProjMethod218();
    virtual void ProjMethod219();
    virtual void ProjMethod220();
    virtual void ProjMethod221();
    virtual void ProjMethod222();
    virtual void ProjMethod223();
    virtual void ProjMethod224();
    virtual void ProjMethod225();
    virtual void ProjMethod226();
    char projData1[0x1ac - 0x110];
    unsigned hDesiredTarget;
    char projData2[0x200 - 0x1b0];
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;
    char projData3[4];
    IntrusiveObjectPtr spTargetLimbObj;
    char projData4[0x260 - 0x210];
    unsigned long long uiFlags;
    bool flag(unsigned n) const { return static_cast<unsigned char>(uiFlags >> n) & 1; }
    void Initialize();
private:
    void RequestArt();
protected:
    bool Check3DLoaded();
};

extern Projectile::Manager* DAT_1458d32f0;

// src: PC_PDB_2019 0x140fcb6d0
void Projectile::Initialize()
{
    SmartPtr_14000ac90 sptarget(hDesiredTarget);
    if (sptarget.p && eTargetLimb != BGSBodyPartDefs::LIMB_NONE) {
        Actor* pActor = sptarget.p->formType == 0x41 ? static_cast<Actor*>(sptarget.p) : 0;
        BGSBodyPartData* pData = pActor ? pActor->GetBodyPartData() : 0;
        NiAVObject* sp3D = sptarget.p->Get3D();
        if (sp3D)
            sp3D->IncRefCount();
        if (pActor && pData && sp3D) {
            BGSBodyPart* pPart = pData->GetBodyPart(eTargetLimb);
            if (pPart)
                spTargetLimbObj = BSUtilities::GetObjectByName(sp3D, pPart->targetName, true, true);
        }
        if (sp3D)
            sp3D->DecRefCount();
    }
    ProjMethod226();
    if (!flag(16)) {
        RequestArt();
        if (flag(0))
            Check3DLoaded();
        DAT_1458d32f0->Add(this);
        uiFlags |= 0x10000;
    }
}
}   // namespace f4m_140fcb6d0

// @f4 0x140fcba30
namespace f4m_140fcba30 {
extern __declspec(thread) unsigned DAT_146a8c9c0; // thread memory context

struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned current) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = current;
  }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

class hknpShape : public hkReferencedObject {
public:
  enum ScaleMode { SCALE_SURFACE, SCALE_VERTICES };
};
struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId
    : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> {
  hknpBodyQualityId() {}
  explicit hknpBodyQualityId(int value)
      : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>(value) {}
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> {
  hknpMaterialId() {}
  explicit hknpMaterialId(int value)
      : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(value) {}
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {
  hknpMotionId() {}
  explicit hknpMotionId(int value)
      : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
  static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags { PROJECTILE_BODY_FLAG = 0x100 };

struct hknpBodyCinfo {
  hknpBodyCinfo();

  const hknpShape *m_shape;
  hkUint32 m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  hkUint32 m_collisionFilterInfo;
  hkFlags<hknpBodyFlags, hkUint32> m_flags;
  hkReal m_collisionLookAheadDistance;
  const char *m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkVector4f m_orientation;
  hkUlong m_spuFlags;
  hkReferencedObject *m_localFrame;
};

struct hknpMaterial {
  hknpMaterial();
  void synchronizeFlags();

  const char *m_name;
  hkUint32 m_isExclusive;
  hkInt32 m_flags;
  hkUint8 m_triggerType;
  char materialState[0x3f];
};

class hknpMotionCinfo {
public:
  unsigned short m_motionPropertiesId;
  hkBool m_enableDeactivation;
  float m_inverseMass, m_massFactor, m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity, m_angularVelocity;
  hknpMotionCinfo();
  void initializeAsKeyFramed(const hknpBodyCinfo *, int);
};
extern void *FUN_1400030d0(size_t) throw();
class hknpPhysicsSystemData : public hkReferencedObject {
public:
  hknpPhysicsSystemData();

  hkArray<hknpMaterial> m_materials;
  hkArray<char> m_motionProperties;
  hkArray<hknpMotionCinfo> m_motionCinfos;
  hkArray<hknpBodyCinfo> m_bodyCinfos;
  hkArray<char> m_constraintCinfos;
  hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
  const char *m_name;
};

class bhkPhysicsSystem {
public:
  void *operator new(size_t size) throw() { return FUN_1400030d0(size); }
  bhkPhysicsSystem(hknpPhysicsSystemData &data);
  char systemState[0x28];
};

class bhkWorld;
class NiAVObject;
class TESObjectCELL;
class BGSProjectile;
class bhkNPCollisionObject {
public:
  struct Methods {
    void *destroy;
    void (*DeleteThis)(bhkNPCollisionObject *);
    void *objectMethods[38];
    void (*SetSceneObject)(bhkNPCollisionObject *, NiAVObject *);
    void *bodyMethods[4];
    void (*CreateInstance)(bhkNPCollisionObject *, bhkWorld *);
    void (*SetWorld)(bhkNPCollisionObject *, bhkWorld *);
  } *methods;
  long refCount;
  NiAVObject *sceneObject;
  char collisionState[0x30 - 0x18];
};
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {
public:
  static void *operator new(size_t n) throw() { return FUN_1400030d0(n); }
  bhkNPCollisionObjectUnlinked(unsigned, bhkPhysicsSystem &);
};
class Projectile;
struct ProjectileMethods {
  void *baseMethods[140];
  NiAVObject *(*Get3D)(Projectile *);
  void *referenceMethods[60];
  bool (*IsBeamProjectile)(Projectile *);
  void *projectileMethods[22];
  unsigned (*GetCollisionGroup)(Projectile *);
  hknpShape *(*GetCollisionShape)(Projectile *);
};
struct Projectile3DState {
  char data[0x20];
  unsigned short flags;
};
class Projectile {
public:
  ProjectileMethods *methods;
  char referenceState[0xb8 - 8];
  TESObjectCELL *parentCell;
  char transform[0x10];
  NiPoint3 location;
  BGSProjectile *objectReference;
  void *extraData;
  Projectile3DState *loadedData;
  char runtimeState[0x170 - 0xf8];
  bhkNPCollisionObject *spCollisionObject;
  bool PhysicsInitialized() const {
    if (!loadedData)
      return false;
    return (loadedData->flags & 1) != 0;
  }
  void InitHavok();
};
extern bhkWorld *FUN_1403b49a0(const TESObjectCELL *);
extern void FUN_141d8d020(NiAVObject *);
extern int FUN_1402fabd0(const BGSProjectile *);
extern void FUN_1400273b0(const hkReferencedObject *);
extern void *FUN_140631aa0(void *, bhkNPCollisionObject *);
extern void FUN_140fd0c20(Projectile *, NiAVObject *);
struct bhkIAddToWorld;
extern bool FUN_141d70a50(bhkWorld *, NiAVObject *, bool, bool, unsigned, bool,
                          const bhkIAddToWorld *);
extern bool FUN_141d810a0(const bhkNPCollisionObject *);
extern void FUN_140fcb600(Projectile *);
extern void FUN_140fd08f0(Projectile *, const NiPoint3 &);
// src: PC_PDB_2019 0x140fcba30
void Projectile::InitHavok() {
  if (PhysicsInitialized() || !parentCell)
    return;
  bhkWorld *world = FUN_1403b49a0(parentCell);
  if (!world || methods->IsBeamProjectile(this))
    return;
  NiAVObject *object = methods->Get3D(this);
  unsigned group = methods->GetCollisionGroup(this);
  if (!spCollisionObject) {
    FUN_141d8d020(object);
    hknpShape *shape = methods->GetCollisionShape(this);
    hknpPhysicsSystemData *data = new hknpPhysicsSystemData;
    hknpBodyCinfo &body = data->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = FUN_1402fabd0(objectReference) | (group << 16);
    body.m_shape = shape;
    body.m_motionId = hknpMotionId(data->m_motionCinfos.getSize());
    body.m_flags.orWith(PROJECTILE_BODY_FLAG);
    hknpMotionCinfo &motion = data->m_motionCinfos.expandOne();
    motion.initializeAsKeyFramed(&body, 1);
    motion.m_motionPropertiesId = 0xffff;
    body.m_materialId = hknpMaterialId(data->m_materials.getSize());
    data->m_materials.expandOne();
    data->m_referencedObjects.pushBack(shape);
    bhkPhysicsSystem *system = new bhkPhysicsSystem(*data);
    FUN_1400273b0(data);
    {
      MemoryContextScope context(65);
      FUN_140631aa0(&spCollisionObject,
                    new bhkNPCollisionObjectUnlinked(0, *system));
      spCollisionObject->methods->SetSceneObject(spCollisionObject, object);
      spCollisionObject->methods->CreateInstance(spCollisionObject, world);
      spCollisionObject->methods->SetWorld(spCollisionObject, world);
    }
    FUN_140fd0c20(this, object);
  }
  if (object != spCollisionObject->sceneObject) {
    FUN_140fd0c20(this, object);
    FUN_141d70a50(world, object, true, false, group, false, 0);
  }
  if (!FUN_141d810a0(spCollisionObject)) {
    bhkNPCollisionObject *old = spCollisionObject;
    if (old) {
      spCollisionObject = 0;
      if (!_InterlockedDecrement(&old->refCount))
        old->methods->DeleteThis(old);
    }
    FUN_140fcb600(this);
  }
  FUN_140fd08f0(this, location);
  if (loadedData)
    loadedData->flags |= 1;
}
}   // namespace f4m_140fcba30

// @f4 0x140fcbf00
#pragma push_macro("VSLOT")
namespace f4m_140fcbf00 {
class NiAVObject;

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;                // 00
    void* pCamera;              // 08 NiCamera*
    uint32_t uiFlags;           // 10
    uint32_t uiRenderObjects;   // 14
    uint32_t uiFadeNodeDepth;   // 18
};

class NiAVObject
{
public:
    void FUN_141ba3be0(NiUpdateData& arData);   // NiAVObject::Update
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC,
        KEYFRAMED,
        FROZEN,
        DEBRIS,
        NUM_PRESETS
    };
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abAllowActivate);

    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dc7b90 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class TESObjectCELL
{
public:
    bhkWorld* FUN_1403b49a0();   // TESObjectCELL::GetbhkWorld
};

#define VSLOT(n) virtual void VirtualSlot##n();

class TESObjectREFR
{
public:
    VSLOT(000) VSLOT(001) VSLOT(002) VSLOT(003) VSLOT(004) VSLOT(005) VSLOT(006) VSLOT(007) VSLOT(008) VSLOT(009)
    VSLOT(010) VSLOT(011) VSLOT(012) VSLOT(013) VSLOT(014) VSLOT(015) VSLOT(016) VSLOT(017) VSLOT(018) VSLOT(019)
    VSLOT(020) VSLOT(021) VSLOT(022) VSLOT(023) VSLOT(024) VSLOT(025) VSLOT(026) VSLOT(027) VSLOT(028) VSLOT(029)
    VSLOT(030) VSLOT(031) VSLOT(032) VSLOT(033) VSLOT(034) VSLOT(035) VSLOT(036) VSLOT(037) VSLOT(038) VSLOT(039)
    VSLOT(040) VSLOT(041) VSLOT(042) VSLOT(043) VSLOT(044) VSLOT(045) VSLOT(046) VSLOT(047) VSLOT(048) VSLOT(049)
    VSLOT(050) VSLOT(051) VSLOT(052) VSLOT(053) VSLOT(054) VSLOT(055) VSLOT(056) VSLOT(057) VSLOT(058) VSLOT(059)
    VSLOT(060) VSLOT(061) VSLOT(062) VSLOT(063) VSLOT(064) VSLOT(065) VSLOT(066) VSLOT(067) VSLOT(068) VSLOT(069)
    VSLOT(070) VSLOT(071) VSLOT(072) VSLOT(073) VSLOT(074) VSLOT(075) VSLOT(076) VSLOT(077) VSLOT(078) VSLOT(079)
    VSLOT(080) VSLOT(081) VSLOT(082) VSLOT(083) VSLOT(084) VSLOT(085) VSLOT(086) VSLOT(087) VSLOT(088) VSLOT(089)
    VSLOT(090) VSLOT(091) VSLOT(092) VSLOT(093) VSLOT(094) VSLOT(095) VSLOT(096) VSLOT(097) VSLOT(098) VSLOT(099)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159)
    VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169)
    VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189)
    VSLOT(190) VSLOT(191) VSLOT(192) VSLOT(193) VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199)
    VSLOT(200) VSLOT(201) VSLOT(202) VSLOT(203) VSLOT(204) VSLOT(205)
    virtual void VirtualSlot206(NiAVObject* apObject3D);   // slot 206 (+0x670)
    virtual NiAVObject* Load3D(bool abBackgroundLoading);

    uint8_t pad008[0xb8 - 0x8];
    TESObjectCELL* parentCell;   // B8
};

class Projectile : public TESObjectREFR
{
public:
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
};

// src: PC_PDB_2019 0x140fcbf00
NiAVObject* Projectile::Load3D(bool abBackgroundLoading)
{
    NiAVObject* p3D = TESObjectREFR::Load3D(abBackgroundLoading);
    if (p3D)
    {
        VirtualSlot206(p3D);
        if (parentCell)
        {
            bhkWorldLock lock(parentCell->FUN_1403b49a0(), bhkWorldLock::kWrite);
            bhkWorld::SetMotion(p3D, hknpMotionPropertiesId::KEYFRAMED, true, false, true);
        }
        NiUpdateData data;
        p3D->FUN_141ba3be0(data);
    }
    return p3D;
}
}   // namespace f4m_140fcbf00
#pragma pop_macro("VSLOT")
