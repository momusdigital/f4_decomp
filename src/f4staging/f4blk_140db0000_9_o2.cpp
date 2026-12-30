// src/f4staging/f4blk_140db0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x140db9040
namespace f4m_140db9040 {
struct Part;
bool FUN_140e48900(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool FUN_140db9040();
};

// Hands the part on when there is one.
bool Owner::FUN_140db9040()
{
    if (part)
        return FUN_140e48900(part);
    return false;
}
}   // namespace f4m_140db9040

// @f4 0x140db9060
namespace f4m_140db9060 {
extern "C" const void* const DAT_142d41040[];

namespace TESObjectREFRDef
{
class IAliasFunctor;
}

struct EnsureAliasCanBePickpocketedFunc
{
    EnsureAliasCanBePickpocketedFunc() : vftable(DAT_142d41040), canPickpocket(true) {}

    const void* vftable;
    bool canPickpocket;
};

class ExtraDataList;
class ExtraAliasInstanceArray : public BSExtraData
{
public:
    void ForEachAlias(TESObjectREFRDef::IAliasFunctor& functor);
};
BSExtraData* GetAliasInstanceArrayExtraData(const ExtraDataList* list);

class TESRace
{
public:
    bool CanBePickpocketed() const { return (flags >> 23 & 1) != 0; }

private:
    char precedingRaceData[0x1a0];
    uint32_t flags;
};

class Actor
{
public:
    bool GetAllowPickpocket() const;

private:
    bool IsInDeadState() const { return (stateFlags & 0x1e0000) == 0x40000; }

    char beforeExtraList[0x100];
    ExtraDataList* spExtraList;
    char beforeStateFlags[0x130 - 0x108];
    uint32_t stateFlags;
    char beforeRace[0x418 - 0x134];
    TESRace* pRace;
};

// src: PC_PDB_2019 0x140db9060
bool Actor::GetAllowPickpocket() const
{
    bool canPickpocket = !IsInDeadState();
    if (canPickpocket) {
        if (pRace && pRace->CanBePickpocketed()) {
            if (ExtraAliasInstanceArray* aliases = static_cast<ExtraAliasInstanceArray*>(GetAliasInstanceArrayExtraData(spExtraList))) {
                EnsureAliasCanBePickpocketedFunc functor;
                aliases->ForEachAlias(*reinterpret_cast<TESObjectREFRDef::IAliasFunctor*>(&functor));
                return functor.canPickpocket;
            }
            return true;
        } else {
            canPickpocket = false;
        }
    }
    return canPickpocket;
}
}   // namespace f4m_140db9060

// @f4 0x140db91f0
namespace f4m_140db91f0 {
char* FUN_140099c60(char*);
void FUN_140408550(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140db91f0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x100));
    char* result2 = FUN_140099c60(value1);
    if (result2 == 0) {
        FUN_140408550(arg0);
    }
}
}   // namespace f4m_140db91f0

// @f4 0x140db9230
namespace f4m_140db9230 {
uint8_t FUN_1409cc980();
bool FUN_1409ccdd0(char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140db9230(char* arg0)
{
    uint32_t out1;
    uint8_t result1 = FUN_1409cc980();
    if (result1 != 0) {
        out1 = 0x1;
        bool result2 = FUN_1409ccdd0(arg0, &out1);
        return result2;
    }
    return false;
}
}   // namespace f4m_140db9230

// @f4 0x140db9270
namespace f4m_140db9270 {
// Stand-in for the callback table reached through the owner at +0x50.
struct CallbackTable {
    void* reserved;
    bool (*invoke)(void* target, void* value, uint32_t unused);
};

// Stand-in for the object reached through the owner at +0x418.
struct SubObject {
    uint8_t pad0[0x1a0];
    uint32_t flags;
};

// Stand-in for the owner object passed in rcx.
struct OwnerObject {
    uint8_t pad0[0x50];
    CallbackTable* callbacks;
    uint8_t pad1[0x130 - 0x58];
    uint32_t state;
    uint8_t pad2[0x418 - 0x134];
    SubObject* sub;
};

void* FUN_14019bf50(OwnerObject* owner);

bool FUN_140db9270(OwnerObject* owner) {
    SubObject* sub = owner->sub;
    uint8_t shifted = static_cast<uint8_t>(sub->flags >> 7);
    if ((shifted & 1u) == 0) {
        goto allow;
    }

    {
        CallbackTable* callbacks = owner->callbacks;
        void* value = FUN_14019bf50(owner);
        if (!callbacks->invoke(&owner->callbacks, value, 0)) {
            goto allow;
        }
    }

    uint32_t mode = (owner->state >> 14) & 7u;
    if (mode == 0 || mode == 5) {
        return false;
    }

allow:
    return true;
}
}   // namespace f4m_140db9270

// @f4 0x140db92f0
namespace f4m_140db92f0 {
__forceinline bool TestBit(uint32_t value, uint32_t bit) {
    return ((value >> bit) & 1) != 0;
}

struct ProcessFlags {
    uint8_t unk00[0x1a0];
    uint32_t flags;
};

class PackageCheck {
public:
    virtual void v00();
    virtual bool Check(void* package, uint32_t mode);
};

struct ActorPackageOwner;
void* FUN_14019bf50(ActorPackageOwner* owner);

struct ActorPackageOwner {
    bool FUN_140db92f0();

    uint8_t unk00[0x50];
    PackageCheck check;
    uint8_t unk58[0xd8];
    uint32_t stateFlags;
    uint8_t unk134[0x2e4];
    ProcessFlags* process;
};

// True when the package applies and the actor is in a neutral state.
bool ActorPackageOwner::FUN_140db92f0() {
    if (TestBit(process->flags, 7) && check.Check(FUN_14019bf50(this), 0) && !(stateFlags & 0x1c000)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140db92f0

// @f4 0x140db9360
namespace f4m_140db9360 {
void FUN_140db94f0();
void FUN_140e78c70(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140db9360(char* arg0)
{
    FUN_140db94f0();
    char* value2 = *reinterpret_cast<char**>(arg0);
    uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*, uint32_t)>(arg0))[192](arg0, 0);
    if (result3 != 0) {
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x300));
        if (value4 != 0) {
            FUN_140e78c70(value4, arg0);
        }
        return;
    }
}
}   // namespace f4m_140db9360

// @f4 0x140db9840
namespace f4m_140db9840 {
class Actor;
class ModelHandleList;
class NiAVObject;
class TESWaterForm;

struct LOADED_REF_DATA {
    ModelHandleList* handleList;
    NiAVObject* data3D;
    TESWaterForm* currentWaterType;
    float relevantWaterHeight;
    float cachedRadius;
    bool havokInitialized : 1;
};

class bhkCharacterController {
    char beforeFallStartHeight[0x328];

public:
    float fFallStartHeight;
    float fFallTime;
    float fGravity;
    float fPitchAngle;
    float fRollAngle;
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
};

class TESObjectREFR;
class ExtraDataList {
public:
    bool RestoreSavedHavokData(TESObjectREFR*);
};

class TESObjectREFR {
protected:
    struct VTable {
        void* earlierMethods[0x420 / sizeof(void*)];
        bool (*detachHavok)(TESObjectREFR*, NiAVObject*);
        void (*initHavok)(TESObjectREFR*);
    };

    const VTable& GetVTable() const { return **reinterpret_cast<const VTable* const*>(this); }

    virtual ~TESObjectREFR();

    char beforeLoadedData[0xf0 - sizeof(void*)];
    LOADED_REF_DATA* pLoadedData;
    class BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
};

class Actor : public TESObjectREFR {
public:
    virtual void ResetHavokPhysics();
    bool RemoveCharController();

private:
    bhkCharacterController* GetCurrentCharController() const
    {
        return pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    }

    char beforeCurrentProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140db9840
void Actor::ResetHavokPhysics()
{
    bhkCharacterController* controller = GetCurrentCharController();
    float pitchAngle = 0.0f;
    float rollAngle = 0.0f;
    float fallStartHeight = 0.0f;
    if (controller) {
        fallStartHeight = controller->fFallStartHeight;
        pitchAngle = controller->fPitchAngle;
        rollAngle = controller->fRollAngle;
    }

    GetVTable().detachHavok(this, 0);
    RemoveCharController();
    GetVTable().initHavok(this);
    const bool havokInitialized = pLoadedData ? pLoadedData->havokInitialized : false;
    if (havokInitialized)
        spExtraList->RestoreSavedHavokData(this);

    controller = GetCurrentCharController();
    if (controller) {
        controller->fFallStartHeight = fallStartHeight;
        controller->fPitchAngle = pitchAngle;
        controller->fRollAngle = rollAngle;
    }
}
}   // namespace f4m_140db9840

// @f4 0x140db9ce0
namespace f4m_140db9ce0 {
class BGSBodyPart;
class BGSExplosion;
class TESObjectCELL;
class TESObjectREFR;
class MagicItem;
class EffectItem;
class MagicCaster;
class Actor;
class TESRace;

class BGSArtObject;
class BGSBodyPart {
public:
  BSFixedString NodeName, TargetName;
  char reactionData[0x38];
  BSFixedString GoreObjectName;
  char explosionSpecialDebris[0x30];
  struct PART_DATA {
    char debrisAndImpactData[0x88];
    BGSArtObject *pArtObject;
    float fExplosionSpecialDebrisScale;
    unsigned char cFlags, cType;
    unsigned char healthAndDebrisCounts[10];
    unsigned char cGeometrySegmentIndex;
  } Data;
};
class BGSDebris {
public:
  void SpawnDebris(TESObjectCELL *, const NiPoint3 &, unsigned, float,
                   TESObjectREFR *) const;
};
class TESRace {
public:
  unsigned char GetOnCrippleDecalCount(BGSBodyPart *);
  class BGSImpactDataSet *GetOnCrippleImpactDataSet(BGSBodyPart *);
  BGSExplosion *GetOnCrippleExplosion(BGSBodyPart *);
  BGSDebris *GetOnCrippleGenericDebris(BGSBodyPart *);
  unsigned char GetOnCrippleGenericDebrisCount(BGSBodyPart *);
  float GetOnCrippleGenericDebrisScale(BGSBodyPart *) const;
};

struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 rows[3];
  NiMatrix3 &operator=(const NiMatrix3 &other) {
    for (int i = 0; i < 3; ++i) {
      NiPoint4 &x = rows[i];
      const NiPoint4 &y = other.rows[i];
      x.x = y.x;
      x.y = y.y;
      x.z = y.z;
      x.w = y.w;
    }
    return *this;
  }
};
class NiTransform;
extern const NiTransform DAT_145c08db0;
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform(const NiTransform &other)
      : m_Rotate(other.m_Rotate), m_fScale(1.f) {
    _mm_store_ps(&m_Translate.x, _mm_load_ps(&other.m_Translate.x));
  }
};
class NiAVObject {
public:
  char objectData[0x70];
  NiTransform m_kWorld;
};
struct SpawnExplosionData {
  BGSExplosion *pExplosionBase;
  TESObjectCELL *pCell;
  TESObjectREFR *pOwnerRef;
  TESObjectREFR *pExplodedRef;
  TESObjectREFR *pSpawnRef;
  MagicItem *pSpell;
  EffectItem *pEffect;
  MagicCaster *pCaster;
  NiPoint3 Origin;
  NiMatrix3 Rotation;
  float fScale;
  SpawnExplosionData()
      : pExplosionBase(0), pCell(0), pOwnerRef(0), pExplodedRef(0),
        pSpawnRef(0), pSpell(0), pEffect(0), pCaster(0), fScale(1.0f) {}
};
class Explosion {
public:
  static Explosion *SpawnExplosion(SpawnExplosionData &);
};
struct ReferenceMethods {
  void *formAndReferenceMethods[145];
  TESRace *(*GetRace)(Actor *);
};
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char referenceData[0xb8 - 8];
  TESObjectCELL *parentCell;
  float GetScale() const;
};
class Actor : public TESObjectREFR {
public:
  void OnCrippleLimb(BGSBodyPart *apBodyPart);
};
class TESModel {
  struct Methods {
    void *componentMethods[7];
    const char *(*GetModel)(TESModel *);
  };

public:
  Methods *methods;
  BSFixedString Model;
};
class BGSTextureSet;
class BGSImpactData {
public:
  char formData[0x20];
  TESModel model;
  char impactProperties[0x38];
  BGSTextureSet *pDecalTextureSet;
};
class BGSDecalEmitter;
class BSTempEffectParticle {
public:
  char particleState[0xe8];
  BGSDecalEmitter *pDecalEmitter;
};
class BGSDecalEmitter {
  char emitterData[0x18];

public:
  BGSDecalEmitter(BSTempEffectParticle *, BGSImpactData *, int) throw();
};
extern class NiAVObject *FUN_140405e50(TESObjectREFR const *self);
extern void FUN_14055d120(class NiAVObject *apObj, unsigned int aiShowIndex,
                          unsigned int aiShowSubindex, bool abDisableOthers,
                          bool abRecurse);
extern class ModelReferenceEffect *
FUN_1401c6740(class TESObjectREFR *apRefObject, class BGSArtObject *apArt);
extern class NiAVObject *FUN_141c93980(class NiAVObject *apScene,
                                       class BSFixedString const &aName,
                                       bool bTestScenegraph, bool abDefer);
extern void FUN_140d9ed50(Actor *self, class BGSBodyPart const &arBodyPart,
                          class NiAVObject const &arGoreObject,
                          float afCutXOffset, class NiTransform &arTransform);
extern class BGSMaterialType *FUN_140d716f0(Actor *self, int aeDamagedLimb);
extern class BGSImpactData *FUN_1404acde0(BGSImpactDataSet *self,
                                          class BGSMaterialType const *apType);
extern unsigned int FUN_141b42170(BSFixedString const *self);
extern class BSTempEffectParticle *
FUN_140734770(class TESObjectCELL *apCell, float afLifetime,
              char const *apParticleFilename, class NiMatrix3 const &aRotation,
              class NiPoint3 const &aPosition, float afScale,
              unsigned int auiFlags, class NiAVObject *apFollowObject);
extern void FUN_140734cc0(BSTempEffectParticle *self,
                          class BGSImpactData *apObject);

// src: PC_PDB_2019 0x140db9ce0
void Actor::OnCrippleLimb(BGSBodyPart *apBodyPart) {
  NiAVObject *root = FUN_140405e50(this);
  if (apBodyPart->Data.cFlags & 0x80)
    FUN_14055d120(root, apBodyPart->Data.cGeometrySegmentIndex, 102, false,
                  true);
  if (apBodyPart->Data.pArtObject)
    FUN_1401c6740(this, apBodyPart->Data.pArtObject);
  NiAVObject *gore =
      FUN_141c93980(root, apBodyPart->GoreObjectName, true, true);
  if (!gore)
    gore = FUN_141c93980(root, apBodyPart->TargetName, true, true);
  NiTransform goreTransform(DAT_145c08db0);
  if (gore)
    FUN_140d9ed50(this, *apBodyPart, *gore, 0.f, goreTransform);
  TESRace *race = methods->GetRace(this);
  BGSExplosion *explosion = race->GetOnCrippleExplosion(apBodyPart);
  BGSDebris *debris = race->GetOnCrippleGenericDebris(apBodyPart);
  unsigned char count = race->GetOnCrippleGenericDebrisCount(apBodyPart);
  float debrisScale = race->GetOnCrippleGenericDebrisScale(apBodyPart);
  unsigned char decalCount = race->GetOnCrippleDecalCount(apBodyPart);
  BGSImpactDataSet *set = race->GetOnCrippleImpactDataSet(apBodyPart);
  if (explosion) {
    SpawnExplosionData data;
    data.pExplosionBase = explosion;
    data.pCell = parentCell;
    data.Origin.x = goreTransform.m_Translate.x;
    data.Origin.y = goreTransform.m_Translate.y;
    data.Origin.z = goreTransform.m_Translate.z;
    data.Rotation = goreTransform.m_Rotate;
    Explosion::SpawnExplosion(data);
  }
  if (debris && count > 0) {
    TESObjectCELL *cell = parentCell;
    debris->SpawnDebris(cell, goreTransform.m_Translate, count,
                        GetScale() * debrisScale, 0);
  }
  BGSMaterialType *material = FUN_140d716f0(this, apBodyPart->Data.cType);
  if (set) {
    BGSImpactData *impact = FUN_1404acde0(set, material);
    if (impact) {
      TESModel *model = &impact->model;
      if (model && FUN_141b42170(&model->Model) && gore) {
        TESObjectCELL *cell = parentCell;
        float scale = GetScale();

        BSTempEffectParticle *particle = FUN_140734770(
            cell, 1.f, model->methods->GetModel(model), gore->m_kWorld.m_Rotate,
            goreTransform.m_Translate, scale, 7, gore);
        if (impact->pDecalTextureSet) {
          FUN_140734cc0(particle, impact);
          particle->pDecalEmitter =
              new BGSDecalEmitter(particle, impact, decalCount);
        }
      }
    }
  }
}
}   // namespace f4m_140db9ce0
