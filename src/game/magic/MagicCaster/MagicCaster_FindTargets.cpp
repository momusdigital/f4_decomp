// src: PC_PDB_2019 0x140c63ac0
#define NDEBUG
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSIntrusiveRefCounted.h"
#include "ENUM_FORM_ID.h"
#include "hkcdRay.h"
#include "Setting.h"
#include <intrin.h>
#include <DirectXMath.h>
#include "NiAVObject.h"
#include "shared/HandleManager.h"
#include "shared/MagicItemTraversalFunctor.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
class TESBoundObject;
class TESObjectCELL;
class AlchemyItem;
class MagicTarget;
class Actor;
class Projectile;
class EffectItem;
namespace BSContainer
{
  enum ForEachResult
  {
    STOP = 0,
    CONTINUE = 1
  };
}
class MagicItem;
class BGSProjectile;
template<> class BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > : public BSUntypedPointerHandle<21,5>
{
public:
  BSPointerHandle(const BSPointerHandle& arHandle) { iBits = arHandle.iBits; }
};
extern __declspec(thread) unsigned int etMemContextS;
extern NiPoint3A NiTransform_PlayerAdjust;   // NiTransform::PlayerAdjust
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;
// the engine's scale from Havok to game units
extern const float fHk2BSScaleSC_PlayerCharacter;
// and from game to Havok units: a header constant, initialised at start-up in each source file that uses it
static const float fBS2HkScaleSC_MagicCaster = 1.0f / fHk2BSScaleSC_PlayerCharacter;
class TESWorldSpace;
class CombatController;
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
  virtual ~TBO_InstanceData();
};
namespace MagicSystem
{
  enum Delivery
  {
    SELF = 0,
    TOUCH = 1,
    AIMED = 2,
    TARGET_ACTOR = 3,
    TARGET_LOCATION = 4
  };
}
enum COL_LAYER
{
  L_UNIDENTIFIED = 0,
  L_STATIC = 1,
  L_ANIMSTATIC = 2,
  L_TRANSPARENT = 3,
  L_CLUTTER = 4,
  L_WEAPON = 5,
  L_PROJECTILE = 6,
  L_SPELL = 7,
  L_BIPED = 8
};
enum BIPED_PART
{
  P_OTHER = 0,
  P_HEAD = 1,
  P_BODY = 2
};
class CFilter
{
public:
  CFilter(COL_LAYER aeLayer, unsigned int auiGroup, BIPED_PART aePart) : uiFilter(static_cast<unsigned int>(aeLayer) | (auiGroup << 16) | (static_cast<unsigned int>(aePart) << 8)) {}
  unsigned int GetFilter() const { return uiFilter; }
  unsigned short GetGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }

  unsigned int uiFilter;
};

extern float fMagicUnitsPerFoot_uValue_str;
extern float fMagicTargetLocationNormalActorRadius_uValue_str;
extern float fMagicTargetLocationExtraLargeActorRadius_uValue_str;
class NiNode
{
public:
  uint64_t unk000;
  uint64_t unk008;
  uint64_t m_kName_pData;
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
  const NiPoint3& GetWorldTranslate() const { return kWorldTranslate; }
  NiPoint3 kWorldTranslate;
};
class TESForm
{
public:
  virtual ~TESForm();
  unsigned int GetFormID() const { return iFormID; }
  uint64_t pSourceFiles;
  unsigned int iFormFlags;
  unsigned int iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  unsigned char pad01b;
  unsigned int pad01c;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
  virtual void refr_vfunc_01();
  virtual void refr_vfunc_02();
  virtual void refr_vfunc_03();
  virtual void refr_vfunc_04();
  virtual void refr_vfunc_05();
  virtual void refr_vfunc_06();
  virtual void refr_vfunc_07();
  virtual void refr_vfunc_08();
  virtual void refr_vfunc_09();
  virtual void refr_vfunc_0a();
  virtual void refr_vfunc_0b();
  virtual void refr_vfunc_0c();
  virtual void refr_vfunc_0d();
  virtual void refr_vfunc_0e();
  virtual void refr_vfunc_0f();
  virtual void refr_vfunc_10();
  virtual void refr_vfunc_11();
  virtual void refr_vfunc_12();
  virtual void refr_vfunc_13();
  virtual void refr_vfunc_14();
  virtual void refr_vfunc_15();
  virtual void refr_vfunc_16();
  virtual void refr_vfunc_17();
  virtual void refr_vfunc_18();
  virtual void refr_vfunc_19();
  virtual void refr_vfunc_1a();
  virtual void refr_vfunc_1b();
  virtual void refr_vfunc_1c();
  virtual void refr_vfunc_1d();
  virtual void refr_vfunc_1e();
  virtual void refr_vfunc_1f();
  virtual void refr_vfunc_20();
  virtual void refr_vfunc_21();
  virtual void refr_vfunc_22();
  virtual void refr_vfunc_23();
  virtual void refr_vfunc_24();
  virtual void refr_vfunc_25();
  virtual void refr_vfunc_26();
  virtual void refr_vfunc_27();
  virtual void refr_vfunc_28();
  virtual void refr_vfunc_29();
  virtual void refr_vfunc_2a();
  virtual void refr_vfunc_2b();
  virtual void refr_vfunc_2c();
  virtual void refr_vfunc_2d();
  virtual void refr_vfunc_2e();
  virtual void refr_vfunc_2f();
  virtual void refr_vfunc_30();
  virtual void refr_vfunc_31();
  virtual void refr_vfunc_32();
  virtual void refr_vfunc_33();
  virtual void refr_vfunc_34();
  virtual void refr_vfunc_35();
  virtual void refr_vfunc_36();
  virtual void refr_vfunc_37();
  virtual void refr_vfunc_38();
  virtual void refr_vfunc_39();
  virtual void refr_vfunc_3a();
  virtual void refr_vfunc_3b();
  virtual void refr_vfunc_3c();
  virtual void refr_vfunc_3d();
  virtual void refr_vfunc_3e();
  virtual void refr_vfunc_3f();
  virtual void refr_vfunc_40();
  virtual void refr_vfunc_41();
  virtual void refr_vfunc_42();
  virtual void refr_vfunc_43();
  virtual void refr_vfunc_44();
  virtual void refr_vfunc_45();
  virtual void refr_vfunc_46();
  virtual void refr_vfunc_47();
  virtual void refr_vfunc_48();
  virtual void refr_vfunc_49();
  virtual void refr_vfunc_4a();
  virtual void refr_vfunc_4b();
  virtual void refr_vfunc_4c();
  virtual void refr_vfunc_4d();
  virtual void refr_vfunc_4e();
  virtual void refr_vfunc_4f();
  virtual void refr_vfunc_50();
  virtual void refr_vfunc_51();
  virtual void refr_vfunc_52();
  virtual void refr_vfunc_53();
  virtual void refr_vfunc_54();
  virtual void refr_vfunc_55();
  virtual void refr_vfunc_56();
  virtual void refr_vfunc_57();
  virtual void refr_vfunc_58();
  virtual void refr_vfunc_59();
  virtual void refr_vfunc_5a();
  virtual void refr_vfunc_5b();
  virtual void refr_vfunc_5c();
  virtual void refr_vfunc_5d();
  virtual void refr_vfunc_5e();
  virtual void refr_vfunc_5f();
  virtual void refr_vfunc_60();
  virtual void refr_vfunc_61();
  virtual void refr_vfunc_62();
  virtual void refr_vfunc_63();
  virtual void refr_vfunc_64();
  virtual void refr_vfunc_65();
  virtual void refr_vfunc_66();
  virtual void refr_vfunc_67();
  virtual void refr_vfunc_68();
  virtual void refr_vfunc_69();
  virtual void refr_vfunc_6a();
  virtual void refr_vfunc_6b();
  virtual void refr_vfunc_6c();
  virtual void refr_vfunc_6d();
  virtual void refr_vfunc_6e();
  virtual void refr_vfunc_6f();
  virtual void refr_vfunc_70();
  virtual void refr_vfunc_71();
  virtual void refr_vfunc_72();
  virtual void refr_vfunc_73();
  virtual void refr_vfunc_74();
  virtual void refr_vfunc_75();
  virtual void refr_vfunc_76();
  virtual void refr_vfunc_77();
  virtual void refr_vfunc_78();
  virtual void refr_vfunc_79();
  virtual void refr_vfunc_7a();
  virtual void refr_vfunc_7b();
  virtual void refr_vfunc_7c();
  virtual MagicTarget* GetMagicTarget();
  virtual void refr_vfunc_7e();
  virtual void refr_vfunc_7f();
  virtual void refr_vfunc_80();
  virtual void refr_vfunc_81();
  virtual void refr_vfunc_82();
  virtual void refr_vfunc_83();
  virtual void refr_vfunc_84();
  virtual void refr_vfunc_85();
  virtual void refr_vfunc_86();
  virtual void refr_vfunc_87();
  virtual void refr_vfunc_88();
  virtual void refr_vfunc_89();
  virtual void refr_vfunc_8a();
  virtual void refr_vfunc_8b();
  virtual NiAVObject* Get3D() const;
  float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;
  bool GetInterior() const;
  TESWorldSpace* GetWorldSpace() const;
  static TESObjectREFR* FindReferenceFor3D(NiAVObject* ap3D);
  bool IsActor() const { return cFormType == 0x41; }
  TESObjectCELL* GetParentCell() const { return pParentCell; }
  const NiPoint3& GetLocation() const { return kLocation; }
  uint64_t unk030;
  uint64_t unk038;
  uint64_t unk040;
  uint64_t unk048;
  uint64_t unk050;
  uint64_t unk058;
  uint64_t unk060;
  uint64_t pSinksA_pBuffer;
  uint64_t unk070;
  uint64_t unk078;
  uint64_t pPendingRegistersA_pBuffer;
  uint64_t unk088;
  uint64_t unk090;
  uint64_t pPendingUnregistersA_pBuffer;
  uint64_t unk0a0;
  uint64_t unk0a8;
  uint64_t unk0b0;
  TESObjectCELL* pParentCell;
  uint64_t unk0c0;
  uint64_t unk0c8;
  NiPoint3 kLocation;
  unsigned int pad0dc;
  uint64_t data_pObjectReference;
  uint64_t unk0e8;
  uint64_t pLoadedData;
  uint64_t pInventoryList;
  uint64_t spExtraList_pPtr;
  uint64_t unk108;
private:
  static TESObjectREFR* pPlayerRefr;
  friend class MagicCaster;
};
class MagicTarget
{
public:
  class IPostCreationModification
  {
  public:
    virtual ~IPostCreationModification();
  };
  class ResultsCollector
  {
  public:
    ResultsCollector(MagicTarget* apTarget, Actor* apCaster, MagicItem* apSpell)
      : pTarget(apTarget), pCaster(apCaster), pSpell(apSpell), usTotal(0), usResisted(0) {}
    ~ResultsCollector() { ReportResults(); }
    void ReportResults();
    MagicTarget* pTarget;
    Actor* pCaster;
    MagicItem* pSpell;
    unsigned short usTotal;
    unsigned short usResisted;
  };
  struct AddTargetData
  {
    AddTargetData(Actor* apCaster, int aeCastingSource, MagicItem* apSpell, EffectItem* apEffect, TESBoundObject* apSource, float afMagnitude, const NiPoint3& arLocation, ResultsCollector* apResultsCollector)
      : pCaster(apCaster), pSpell(apSpell), pEffect(apEffect), pSource(apSource), pResultsCollector(apResultsCollector), kExplosionLocation(arLocation), fMagnitude(afMagnitude), eCastingSource(aeCastingSource), bAreaTarget(false), bDualCast(false) {}
    Actor* pCaster;
    MagicItem* pSpell;
    EffectItem* pEffect;
    TESBoundObject* pSource;
    IPostCreationModification* pCallback;
    ResultsCollector* pResultsCollector;
    NiPoint3 kExplosionLocation;
    float fMagnitude;
    int eCastingSource;
    bool bAreaTarget;
    bool bDualCast;
  };
  virtual ~MagicTarget();
  virtual bool AddTarget(AddTargetData& arData);
  Actor* GetTargetAsActor();
  bool CheckAddiction(AlchemyItem* apItem);
};
class Actor : public TESObjectREFR, public MagicTarget
{
public:
  virtual void actor_vfunc_8d();
  virtual void actor_vfunc_8e();
  virtual void actor_vfunc_8f();
  virtual void actor_vfunc_90();
  virtual void actor_vfunc_91();
  virtual void actor_vfunc_92();
  virtual void actor_vfunc_93();
  virtual void actor_vfunc_94();
  virtual void actor_vfunc_95();
  virtual void actor_vfunc_96();
  virtual void actor_vfunc_97();
  virtual void actor_vfunc_98();
  virtual void actor_vfunc_99();
  virtual void actor_vfunc_9a();
  virtual void actor_vfunc_9b();
  virtual void actor_vfunc_9c();
  virtual void actor_vfunc_9d();
  virtual void actor_vfunc_9e();
  virtual void actor_vfunc_9f();
  virtual void actor_vfunc_a0();
  virtual void actor_vfunc_a1();
  virtual void actor_vfunc_a2();
  virtual void actor_vfunc_a3();
  virtual void actor_vfunc_a4();
  virtual void actor_vfunc_a5();
  virtual void actor_vfunc_a6();
  virtual void actor_vfunc_a7();
  virtual void actor_vfunc_a8();
  virtual void actor_vfunc_a9();
  virtual void actor_vfunc_aa();
  virtual void actor_vfunc_ab();
  virtual void actor_vfunc_ac();
  virtual void actor_vfunc_ad();
  virtual void actor_vfunc_ae();
  virtual void actor_vfunc_af();
  virtual void actor_vfunc_b0();
  virtual void actor_vfunc_b1();
  virtual void actor_vfunc_b2();
  virtual void actor_vfunc_b3();
  virtual void actor_vfunc_b4();
  virtual void actor_vfunc_b5();
  virtual void actor_vfunc_b6();
  virtual void actor_vfunc_b7();
  virtual void actor_vfunc_b8();
  virtual void actor_vfunc_b9();
  virtual void actor_vfunc_ba();
  virtual void actor_vfunc_bb();
  virtual void actor_vfunc_bc();
  virtual void actor_vfunc_bd();
  virtual void actor_vfunc_be();
  virtual void actor_vfunc_bf();
  virtual void actor_vfunc_c0();
  virtual void actor_vfunc_c1();
  virtual void actor_vfunc_c2();
  virtual void actor_vfunc_c3();
  virtual void actor_vfunc_c4();
  virtual void actor_vfunc_c5();
  virtual void actor_vfunc_c6();
  virtual float GetHeading() const;
  float GetHeight() const;
  bool GetGhost() const;
  CFilter GetCollisionFilter() const;
  float GetLooking() const;
  CombatController* GetCombatController() const { return pCombatController; }
  uint64_t pPostUpdateDispelList;
  uint64_t unk120;
  uint64_t unk128;
  uint64_t unk130;
  uint64_t unk138;
  uint64_t unk140;
  uint64_t unk148;
  uint64_t unk150;
  uint64_t unk158;
  uint64_t unk160;
  uint64_t unk168;
  uint64_t unk170;
  uint64_t unk178;
  uint64_t unk180;
  uint64_t unk188;
  uint64_t unk190;
  uint64_t unk198;
  uint64_t unk1a0;
  uint64_t unk1a8;
  uint64_t unk1b0;
  uint64_t unk1b8;
  uint64_t unk1c0;
  uint64_t unk1c8;
  uint64_t pSinksA_pBuffer;
  uint64_t unk1d8;
  uint64_t unk1e0;
  uint64_t pPendingRegistersA_pBuffer;
  uint64_t unk1f0;
  uint64_t unk1f8;
  uint64_t unk200;
  uint64_t unk208;
  uint64_t unk210;
  uint64_t unk218;
  uint64_t unk220;
  uint64_t unk228;
  uint64_t unk230;
  uint64_t unk238;
  uint64_t unk240;
  uint64_t unk248;
  uint64_t unk250;
  uint64_t unk258;
  uint64_t unk260;
  uint64_t unk268;
  uint64_t unk270;
  uint64_t unk278;
  uint64_t unk280;
  uint64_t unk288;
  uint64_t unk290;
  uint64_t unk298;
  uint64_t unk2a0;
  uint64_t unk2a8;
  uint64_t pPendingUnregistersA_pBuffer;
  uint64_t unk2b8;
  uint64_t unk2c0;
  uint64_t unk2c8;
  uint64_t unk2d0;
  uint64_t unk2d8;
  uint64_t unk2e0;
  uint64_t unk2e8;
  uint64_t pEditorLocForm;
  uint64_t pEditorLocation;
  uint64_t pCurrentProcess;
  uint64_t pActorMover;
  uint64_t pSpeakingAnimArchType;
  uint64_t spMovementController_pPtr;
  uint64_t pInitialPackage;
  CombatController* pCombatController;
};
class PlayerCharacter : public Actor
{
};
extern NiPointer<PlayerCharacter> pPlayer;
class CombatController
{
public:
  BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > GetAimTarget(unsigned int auiAimTargetID) const;
};
class ViewCasterBase
{
public:
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > QActivatePickRef() const;
};
class ViewCaster : public ViewCasterBase
{
};
extern ViewCaster* BSTSingletonSDMBase_pinstanceS_ViewCaster;
class TESWorldSpace
{
public:
  TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& arPoint) const;
};
NiPoint3& HK2NI_NiPoint3(NiPoint3& arNiP, const hkVector4f& arhkV);
class BGSObjectInstance
{
public:
  BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

  TESForm* pObject;  // 00
  ~BGSObjectInstance()
  {
    TBO_InstanceData* pInstanceData = spInstanceData;
    if (pInstanceData && pInstanceData->DecRef() == 0)
      delete pInstanceData;
  }

  TBO_InstanceData* spInstanceData;  // 08: BSTSmartPointer<TBO_InstanceData>
};

class BGSEntryPoint
{
public:
  enum ENTRY_POINT
  {
    MOD_SPELL_RANGE = 0x58
  };

  static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apCaster, ...);
};

class BGSExplosion
{
public:
  uint64_t unk000;
  uint64_t SourceFiles_pArray;
  uint64_t unk010;
  uint64_t unk018;
  uint64_t unk020;
  uint64_t unk028;
  uint64_t unk030;
  uint64_t ObjectTemplate_ItemA_pBuffer;
  uint64_t unk040;
  uint64_t unk048;
  uint64_t unk050;
  uint64_t PreviewTransform_pTransform;
  uint64_t SoundTagComponent;
  uint64_t unk068;
  uint64_t strFullName_StringData_pData;
  uint64_t unk078;
  uint64_t cModel_pData;
  uint64_t pTexturesA;
  uint64_t pMaterialsA;
  uint64_t pAddonsA;
  uint64_t unk0a0;
  uint64_t unk0a8;
  uint64_t pFormEnchanting;
  uint64_t unk0b8;
  uint64_t unk0c0;
  uint64_t unk0c8;
  uint64_t pFormImageSpaceModifying;
  uint64_t Data_pLight;
  uint64_t Data_pSound1;
  uint64_t Data_pSound2;
  uint64_t Data_pImpactDataSet;
  uint64_t Data_pImpactPlacedObject;
  uint64_t Data_pSpawnProjectile;
  uint64_t unk108;
  uint64_t unk110;
  uint64_t unk118;
  uint64_t unk120;
  uint64_t unk128;
  float fUnk130;
};
class EffectSetting
{
public:
  bool DoesExplosionHandleMagicFindTargets() const;
  bool GetAreaUsesNavmesh() const { return bAreaUsesNavmesh; }
  uint64_t unk000;
  uint64_t SourceFiles_pArray;
  uint64_t unk010;
  uint64_t unk018;
  uint64_t unk020;
  uint64_t strFullName_StringData_pData;
  uint64_t unk030;
  uint64_t pMenuDispObject;
  uint64_t unk040;
  uint64_t unk048;
  uint64_t pKeywordsA;
  uint64_t unk058;
  uint64_t pFilterValidationFunction;
  uint64_t pFilterValidationItem;
  unsigned int bFlag0 : 1;
  unsigned int bFlag1 : 1;
  unsigned int bFlag2 : 1;
  unsigned int bAreaUsesNavmesh : 1;
  unsigned int pad074;
  uint64_t data_pAssociatedForm;
  uint64_t data_pAssociatedSkill;
  uint64_t data_pResistVariable;
  uint64_t unk090;
  uint64_t data_pLight;
  uint64_t unk0a0;
  uint64_t data_pEffectShader;
  uint64_t data_pEnchantEffect;
  uint64_t unk0b8;
  uint64_t unk0c0;
  uint64_t unk0c8;
  int eArchetype;
  unsigned int pad0d4;
  uint64_t data_pPrimaryAV;
  uint64_t data_pProjectileBase;
  BGSExplosion* pExplosion;
  unsigned int data_eCastingType;
  int eCastingType;
};
class EffectItem
{
public:
  int GetArea() const;
  float GetMagnitude() const;
  EffectSetting* GetEffectSetting() const { return pEffectSetting; }
  int GetCastingType() const { return pEffectSetting ? pEffectSetting->eCastingType : 0; }
  float fMagnitude;
  int iArea;
  int iDuration;
  unsigned int pad00c;
  EffectSetting* pEffectSetting;
};
namespace EffectArchetypes
{
  enum ArchetypeID {};
  ENUM_FORM_ID GetAssociatedFormType(ArchetypeID aeArchetype);
}
template<class T> class HeapArray : public BSTArray<T, BSTArrayHeapAllocator>
{
public:
  ~HeapArray() { Clear(); }
  void Clear()
  {
    if (this->data)
    {
      this->Deallocate();
      this->size = 0;
    }
  }
  T operator[](unsigned int i) const { return static_cast<const T*>(this->data)[i]; }
};
class MagicItem : public TESForm
{
public:
  virtual ~MagicItem();
  virtual void magicitem_vfunc_01();
  virtual void magicitem_vfunc_02();
  virtual void magicitem_vfunc_03();
  virtual void magicitem_vfunc_04();
  virtual void magicitem_vfunc_05();
  virtual void magicitem_vfunc_06();
  virtual void magicitem_vfunc_07();
  virtual void magicitem_vfunc_08();
  virtual void magicitem_vfunc_09();
  virtual void magicitem_vfunc_0a();
  virtual void magicitem_vfunc_0b();
  virtual void magicitem_vfunc_0c();
  virtual void magicitem_vfunc_0d();
  virtual void magicitem_vfunc_0e();
  virtual void magicitem_vfunc_0f();
  virtual void magicitem_vfunc_10();
  virtual void magicitem_vfunc_11();
  virtual void magicitem_vfunc_12();
  virtual void magicitem_vfunc_13();
  virtual void magicitem_vfunc_14();
  virtual void magicitem_vfunc_15();
  virtual void magicitem_vfunc_16();
  virtual void magicitem_vfunc_17();
  virtual void magicitem_vfunc_18();
  virtual void magicitem_vfunc_19();
  virtual void magicitem_vfunc_1a();
  virtual void magicitem_vfunc_1b();
  virtual void magicitem_vfunc_1c();
  virtual void magicitem_vfunc_1d();
  virtual void magicitem_vfunc_1e();
  virtual void magicitem_vfunc_1f();
  virtual void magicitem_vfunc_20();
  virtual void magicitem_vfunc_21();
  virtual void magicitem_vfunc_22();
  virtual void magicitem_vfunc_23();
  virtual void magicitem_vfunc_24();
  virtual void magicitem_vfunc_25();
  virtual void magicitem_vfunc_26();
  virtual void magicitem_vfunc_27();
  virtual void magicitem_vfunc_28();
  virtual void magicitem_vfunc_29();
  virtual void magicitem_vfunc_2a();
  virtual void magicitem_vfunc_2b();
  virtual void magicitem_vfunc_2c();
  virtual void magicitem_vfunc_2d();
  virtual void magicitem_vfunc_2e();
  virtual void magicitem_vfunc_2f();
  virtual void magicitem_vfunc_30();
  virtual void magicitem_vfunc_31();
  virtual void magicitem_vfunc_32();
  virtual void magicitem_vfunc_33();
  virtual void magicitem_vfunc_34();
  virtual void magicitem_vfunc_35();
  virtual void magicitem_vfunc_36();
  virtual void magicitem_vfunc_37();
  virtual void magicitem_vfunc_38();
  virtual void magicitem_vfunc_39();
  virtual void magicitem_vfunc_3a();
  virtual void magicitem_vfunc_3b();
  virtual void magicitem_vfunc_3c();
  virtual void magicitem_vfunc_3d();
  virtual void magicitem_vfunc_3e();
  virtual void magicitem_vfunc_3f();
  virtual void magicitem_vfunc_40();
  virtual void magicitem_vfunc_41();
  virtual void magicitem_vfunc_42();
  virtual void magicitem_vfunc_43();
  virtual void magicitem_vfunc_44();
  virtual void magicitem_vfunc_45();
  virtual void magicitem_vfunc_46();
  virtual void magicitem_vfunc_47();
  virtual void magicitem_vfunc_48();
  virtual void magicitem_vfunc_49();
  virtual void magicitem_vfunc_4a();
  virtual void magicitem_vfunc_4b();
  virtual void magicitem_vfunc_4c();
  virtual void magicitem_vfunc_4d();
  virtual void magicitem_vfunc_4e();
  virtual void magicitem_vfunc_4f();
  virtual void magicitem_vfunc_50();
  virtual void magicitem_vfunc_51();
  virtual void magicitem_vfunc_52();
  virtual void magicitem_vfunc_53();
  virtual void magicitem_vfunc_54();
  virtual void magicitem_vfunc_55();
  virtual void magicitem_vfunc_56();
  virtual void magicitem_vfunc_57();
  virtual void magicitem_vfunc_58();
  virtual void magicitem_vfunc_59();
  virtual void magicitem_vfunc_5a();
  virtual void magicitem_vfunc_5b();
  virtual void magicitem_vfunc_5c();
  virtual void magicitem_vfunc_5d();
  virtual void magicitem_vfunc_5e();
  virtual void magicitem_vfunc_5f();
  virtual void magicitem_vfunc_60();
  virtual void magicitem_vfunc_61();
  virtual void magicitem_vfunc_62();
  virtual void magicitem_vfunc_63();
  virtual void magicitem_vfunc_64();
  virtual void magicitem_vfunc_65();
  virtual void magicitem_vfunc_66();
  virtual int GetSpellType() const;
  virtual void magicitem_vfunc_68();
  virtual int GetCastingType() const;
  virtual void magicitem_vfunc_6a();
  virtual int GetDelivery() const;
  virtual void magicitem_vfunc_6c();
  virtual void magicitem_vfunc_6d();
  virtual float GetRange() const;
  virtual void magicitem_vfunc_6f();
  virtual bool IgnoresLineOfSight() const;
  void Traverse(MagicItemTraversalFunctor& arFunctor) const;
  bool HasSummonedActorEffect();
  uint64_t unk020;
  uint64_t unk028;
  uint64_t unk030;
  uint64_t ObjectTemplate_ItemA_pBuffer;
  uint64_t unk040;
  uint64_t unk048;
  uint64_t unk050;
  uint64_t PreviewTransform_pTransform;
  uint64_t SoundTagComponent;
  uint64_t unk068;
  uint64_t strFullName_StringData_pData;
  uint64_t unk078;
  uint64_t unk080;
  uint64_t pKeywordsA;
  uint64_t unk090;
  HeapArray<EffectItem*> listOfEffects;
};
class MagicItemDataCollector : public MagicItemTraversalFunctor
{
public:
  MagicItemDataCollector(MagicItem& arItem);
  EffectItem* GetExplosionEffect() const { return pExplosionEffect; }
  virtual ~MagicItemDataCollector() {}
  virtual int operator()(EffectItem* apEffect);
  uint64_t result;
  HeapArray<EffectItem*> ProjectileEffects;
  EffectItem* pControllingEffect;
  uint64_t unk030;
  EffectItem* pExplosionEffect;
  float fExplosionArea;
  unsigned int pad044;
  bool bLargeActor;
};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
  BSScrapArray(unsigned int auiCount)
  {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    this->InitialReserve(allocator, auiCount, sizeof(T));
  }
  ~BSScrapArray() { Clear(); }
  void Clear()
  {
    if (this->data)
    {
      unsigned int uiSize = this->size;
      if (uiSize)
      {
        T* pitem = static_cast<T*>(this->data);
        uint64_t uiCount = uiSize;
        do
        {
          pitem->~T();
          ++pitem;
        } while (--uiCount);
      }
      this->Deallocate();
      this->size = 0;
    }
  }
  BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(!this->size ? 0 : static_cast<T*>(this->data)); }
  BSTArrayIterator<T> end() { return BSTArrayIterator<T>(!this->size ? 0 : static_cast<T*>(this->data) + this->size); }
  template <class TFunctor>
  BSContainer::ForEachResult ForEach(TFunctor& arFunctor)
  {
    BSContainer::ForEachResult result = BSContainer::CONTINUE;
    BSTArrayIterator<T> it = begin();
    BSTArrayIterator<T> itEnd = end();
    for (; it != itEnd; ++it)
    {
      result = arFunctor(*it);
      if (result != BSContainer::CONTINUE)
        break;
    }
    return result;
  }
};
class BSPathingCell
{
public:
  virtual ~BSPathingCell();
  void IncRef() { _InterlockedIncrement(&iRefCount); }
  long DecRef() { return _InterlockedDecrement(&iRefCount); }
  long iRefCount;
};
struct BSTSmartPointerIntrusiveRefCount
{
  template<class T> static void Acquire(T* apObject) { apObject->IncRef(); }
};
template<class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
  BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr) { if (arPtr.pPtr) RefCountPolicy::Acquire(arPtr.pPtr); }
  ~BSTSmartPointer() { T* p = pPtr; if (p && p->DecRef() == 0) delete p; }
  operator T*() const { return pPtr; }
  T* pPtr;
};
class BSPathingLocation
{
public:
  BSPathingLocation();
  BSPathingLocation(const NiPoint3& arLocation, const BSTSmartPointer<BSPathingCell>& arCell);
  ~BSPathingLocation();
  const BSTSmartPointer<BSPathingCell>& GetCell() const;
  NiPoint3 Location;
  unsigned int pad00c;
  uint64_t pNavMesh;
  uint64_t pNavMeshes;
  BSTSmartPointer<BSPathingCell> spCell;
  uint64_t usTriangle;
};
struct FindTriangleForLocationFilter
{
public:
  virtual ~FindTriangleForLocationFilter() {}
};
struct FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter
{
public:
  FindTriangleForLocationFilterCheckDeltaZ() : fMaxDeltaZUp(3.402823466e+38f), fMaxDeltaZDown(3.402823466e+38f) {}
  float fMaxDeltaZUp;
  float fMaxDeltaZDown;
};
struct AvoidNode
{
  uint64_t unk00;
};
class BSPathingAvoidNodeArray
{
public:
  BSPathingAvoidNodeArray() : uiUnk18(0) {}
  ~BSPathingAvoidNodeArray() { AvoidNodes.Clear(); }
  HeapArray<AvoidNode> AvoidNodes;
  unsigned int uiUnk18;
};
class ProcessLists
{
public:
  class GetActorsFilter
  {
  public:
    virtual bool operator()(Actor* apActor);
  };
  void GetActorsWithinRangeOfPointFilter(const NiPoint3& arPoint, float afRange, BSScrapArray<NiPointer<TESObjectREFR> >& arActors, GetActorsFilter& arFilter) const;
  uint64_t unk000;
  uint64_t unk008;
  uint64_t MovementSyncSema_hSemaphore;
  uint64_t unk018;
  uint64_t unk020;
  uint64_t unk028;
  uint64_t unk030;
  uint64_t unk038;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* pHighActorHandles;
  unsigned int uiHighActorCapacity;
  unsigned int pad04c;
  unsigned int uiHighActorCount;
};
class ActorTargetCheck : public ProcessLists::GetActorsFilter
{
public:
  ActorTargetCheck(const NiPoint3& arLocation, Actor* apCaster, bool abIgnoreLOS) : pLocation(&arLocation), pCaster(apCaster), bIgnoreLOS(abIgnoreLOS) {}
  virtual bool operator()(Actor* apActor);
  const NiPoint3* pLocation;
  Actor* pCaster;
  bool bIgnoreLOS;
};
class Pathing
{
public:
  BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectCELL* apCell);
  bool FindClosestPointOnNavmesh(const BSTSmartPointer<BSPathingCell>& arCell, const NiPoint3& arLocation, FindTriangleForLocationFilter& arFilter, NiPoint3& arResult);
  class AddAvoidNodesForActorFunctor
  {
  public:
    AddAvoidNodesForActorFunctor(BSPathingAvoidNodeArray& arAvoidNodes, const Actor& arActor, float afSearchRadius);
    bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > aActor);
    NiPoint3 kLocation;
    BSPathingAvoidNodeArray& rAvoidNodes;
    const Actor& rActor;
    float fActorRadius;
    float fSearchRadius;
  };
};
class NavMeshSearchFitSphere
{
public:
  NavMeshSearchFitSphere();
  virtual ~NavMeshSearchFitSphere();
  bool FindClosestLocationForSphere(BSPathingLocation& arStart, float afSearchRadius, float afSphereRadius, BSPathingLocation& arResult, BSPathingAvoidNodeArray* apAvoidNodes, unsigned char aucFlags, bool abAllowPartial);
  uint64_t unk008;
  uint64_t NodeHeap_Arena_pHead;
  uint64_t NodeHeap_Arena_ppTail;
  uint64_t NodeHeap_Arena_pCurr;
  uint64_t NodeHeap_Arena_pAvail;
  uint64_t NodeHeap_Arena_pCurrAddPos;
  uint64_t NodeHeap_Arena_pCurrHeadPos;
  uint64_t unk040;
  uint64_t unk048;
  uint64_t unk050;
  uint64_t AStarNodeMap_pRoot;
  uint64_t AStarNodeMap_pAvailNodes;
  uint64_t unk068;
  uint64_t unk070;
  uint64_t unk078;
  uint64_t unk080;
  uint64_t unk088;
  uint64_t unk090;
  uint64_t unk098;
  uint64_t unk0a0;
  uint64_t unk0a8;
  uint64_t unk0b0;
  uint64_t unk0b8;
  uint64_t unk0c0;
  uint64_t unk0c8;
  uint64_t unk0d0;
  uint64_t unk0d8;
  uint64_t unk0e0;
  uint64_t unk0e8;
  uint64_t unk0f0;
  uint64_t unk0f8;
  uint64_t unk100;
  uint64_t unk108;
  uint64_t pBestNodeSoFar;
  uint64_t pLastSearchedNode;
  uint64_t pStartAStarNode;
  uint64_t SearchTimer_iStartTime;
  uint64_t SearchTimer_iTargetTime;
  uint64_t unk138;
  uint64_t unk140;
  uint64_t unk148;
  uint64_t unk150;
  uint64_t unk158;
  uint64_t unk160;
  uint64_t unk168;
  uint64_t unk170;
  uint64_t unk178;
  uint64_t keepMeshesAround_pBuffer;
  uint64_t unk188;
  uint64_t unk190;
  uint64_t pAvoidNodeArray;
  uint64_t unk1a0;
  uint64_t unk1a8;
};
template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
  class Entry
  {
  public:
    bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
    unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
    unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template<class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
  typedef T PointerType;
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
  {
    if (arHandle.iBits)
    {
      const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
      const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
      const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
      arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
      if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
      {
        arspSmartPointerOut = 0;
      }
    }
    else
    {
      arspSmartPointerOut = 0;
    }
    return arspSmartPointerOut != 0;
  }
};
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TInterface::PointerType>
{
public:
  BSPointerHandleSmartPointer(const BSPointerHandle<typename TInterface::PointerType, BSUntypedPointerHandle<21, 5> >& ahHandle)
  {
    TInterface::GetSmartPointer(ahHandle, *this);
  }
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
struct hknpQueryFilterData
{
  hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
  unsigned short m_materialId;
  unsigned int m_collisionFilterInfo;
  uint64_t m_userData;
};
class hknpCollisionFilter;
struct hknpCollisionQuery
{
  hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }
  hknpCollisionFilter* m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
struct __declspec(align(16)) hknpRayCastQuery : public hknpCollisionQuery
{
  hknpRayCastQuery() : m_flags(0) {}
  hkcdRay m_ray;
  unsigned int m_flags;
};
struct __declspec(align(16)) hknpCollisionResult
{
  struct BodyInfo
  {
    unsigned int m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned int m_shapeKey;
    unsigned int m_shapeCollisionFilterInfo;
    uint64_t m_shapeUserData;
  };
  hknpCollisionResult() { clear(); }
  void clear()
  {
    m_queryType = 0;
    m_position.setZero();
    m_normal = _mm_setzero_ps();
    m_hitResult = 0;
    m_fraction = 3.40282002e+38f;
    m_queryBodyInfo.m_bodyId = 0x7fffffff;
    m_queryBodyInfo.m_shapeKey = 0xffffffff;
    m_queryBodyInfo.m_shapeMaterialId = 0xffff;
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = 0x7fffffff;
    m_hitBodyInfo.m_shapeKey = 0xffffffff;
    m_hitBodyInfo.m_shapeMaterialId = 0xffff;
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
  }
  hkVector4f m_position;
  __m128 m_normal;
  float m_fraction;
  unsigned int pad024;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned int m_queryType;
  unsigned int m_hitResult;
};
class bhkPickData
{
public:
  struct CastWorld
  {
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void Destroy();
    union
    {
      unsigned int uiRefCount;
      struct
      {
        unsigned short usCount;
        unsigned short usRefs;
      };
    };
    void Release()
    {
      unsigned int uiOld;
      unsigned int uiNew;
      do
      {
        uiOld = uiRefCount;
        uiNew = (((uiOld - 1) ^ uiOld) & 0xffff) ^ uiOld;
      } while (static_cast<unsigned int>(_InterlockedCompareExchange(reinterpret_cast<long*>(&uiRefCount), uiNew, uiOld)) != uiOld);
      if ((uiNew & 0xffff) == 0)
        Destroy();
    }
  };
  bhkPickData()
    : pCastWorld(0), uiCustomCollideLayers(0), pCollector(0), eCollectorType(3),
     bIncrementPickTime(true), bAllowFailedPicks(true), bPickFailed(false)
  {
  }
  ~bhkPickData()
  {
    if (pCastWorld && pCastWorld->usRefs)
      pCastWorld->Release();
  }
  bool HasHit() const;
  void SetFilter(const CFilter& arFilter) { npCastQuery.m_filterData.m_collisionFilterInfo = arFilter.GetFilter(); }
  hkcdRay& GetRay() { return npCastQuery.m_ray; }
  const hkVector4f& GetHitPosition() const { return npResult.m_position; }
  hknpRayCastQuery npCastQuery;
  hknpCollisionResult npResult;
  CastWorld* pCastWorld;
  uint64_t uiCustomCollideLayers;
  uint64_t pCollector;
  int eCollectorType;
  bool bIncrementPickTime;
  bool bAllowFailedPicks;
  bool bPickFailed;
};
class TESObjectCELL
{
public:
  NiAVObject* Pick(bhkPickData& arPickData);
};
class ScopedCollisionLayer
{
public:
  ScopedCollisionLayer(unsigned int auiLayer) : uiPrevious(etMemContextS) { etMemContextS = auiLayer; }
  ~ScopedCollisionLayer() { etMemContextS = uiPrevious; }
  unsigned int uiPrevious;
};
class MagicCaster
{
public:
  struct PostCreationCallback : public MagicTarget::IPostCreationModification
  {
  public:
    PostCreationCallback(MagicCaster& arCaster, bool abLoadCast, EffectItem* apEffect, EffectItem* apControllingEffect, float afEffectivenessMult, bool abAdjustOnlyHostile, bool abSummon, const NiPoint3& arLocation, Projectile* apProjectile)
      : pCaster(&arCaster), pEffect(apEffect), pControllingEffect(apControllingEffect), pProjectile(apProjectile), fEffectivenessMult(afEffectivenessMult), pLocation(&arLocation), bLoadCast(abLoadCast), bAdjustOnlyHostileEffectiveness(abAdjustOnlyHostile), bSummon(abSummon), bUnk43(false), bUnk44(false)
    {
      pCasterActor = pCaster->GetCasterAsActor();
    }
    MagicCaster* pCaster;
    EffectItem* pEffect;
    EffectItem* pControllingEffect;
    Actor* pCasterActor;
    Projectile* pProjectile;
    float fEffectivenessMult;
    const NiPoint3* pLocation;
    bool bLoadCast;
    bool bAdjustOnlyHostileEffectiveness;
    bool bSummon;
    bool bUnk43;
    bool bUnk44;
  };
  class FindTargetsInAreaFunctor
  {
  public:
    FindTargetsInAreaFunctor(MagicCaster* apCaster, MagicTarget* apIgnoredTarget, EffectItem* apEffect, EffectItem* apControllingEffect, MagicItem* apSpell, TESBoundObject* apSource, float afEffectivenessMult, const NiPoint3& arLocation, Projectile* apProjectile, bool abLoadCast, bool abAdjustOnlyHostile, bool abSummon, bool abIgnoreDistance)
      : pCaster(apCaster), pIgnoredTarget(apIgnoredTarget), pEffect(apEffect), pControllingEffect(apControllingEffect), pSpell(apSpell), pSource(apSource), fEffectivenessMult(afEffectivenessMult), pLocation(&arLocation), pProjectile(apProjectile), uiTargetCount(0), bLoadCast(abLoadCast), bAdjustOnlyHostileEffectiveness(abAdjustOnlyHostile), bSummon(abSummon), bIgnoreDistance(abIgnoreDistance), bUnk60(false) {}
    BSContainer::ForEachResult operator()(TESObjectREFR* apRef);
    MagicCaster* pCaster;
    MagicTarget* pIgnoredTarget;
    EffectItem* pEffect;
    EffectItem* pControllingEffect;
    MagicItem* pSpell;
    TESBoundObject* pSource;
    Actor* pCasterActor;
    float fEffectivenessMult;
    const NiPoint3* pLocation;
    float fAreaSquared;
    Projectile* pProjectile;
    unsigned int uiTargetCount;
    bool bLoadCast;
    bool bAdjustOnlyHostileEffectiveness;
    bool bSummon;
    bool bIgnoreDistance;
    bool bUnk60;
  };
  virtual ~MagicCaster();
  virtual void caster_vfunc_01();
  virtual void caster_vfunc_02();
  virtual MagicTarget* FindTouchTarget();
  virtual void caster_vfunc_04();
  virtual void caster_vfunc_05();
  virtual void caster_vfunc_06();
  virtual void caster_vfunc_07();
  virtual void caster_vfunc_08();
  virtual void caster_vfunc_09();
  virtual void caster_vfunc_0a();
  virtual void caster_vfunc_0b();
  virtual void caster_vfunc_0c();
  virtual Actor* GetCasterAsActor() const;
  virtual TESObjectREFR* GetCasterStatsObject(Actor** appCasterActor) const;
  virtual NiNode* GetMagicNode();
  virtual void caster_vfunc_10();
  virtual void caster_vfunc_11();
  virtual void caster_vfunc_12();
  virtual void caster_vfunc_13();
  virtual void caster_vfunc_14();
  virtual void caster_vfunc_15();
  virtual int GetCastingSource() const;
  virtual bool GetIsDualCasting() const;
  bool FindTargets(float afEffectivenessMult, unsigned int& aruiTargetCount, TESBoundObject* apSource, bool abLoadCast, bool abAdjustOnlyHostileEffectiveness);
  void FinishCast();
  bool CheckWillKill(TESObjectREFR* apTarget, MagicItem* apSpell);
  void ExplodeActor(Actor* apActor, NiPoint3 aLocation, EffectItem* apEffect);
protected:
  MagicItem* GetCurrentSpell() const { return pCurrentSpell; }
  unsigned int GetAimTargetID() const { MagicItem* pspell = GetCurrentSpell(); unsigned int uisource = GetCastingSource(); return uisource | (pspell ? pspell->GetFormID() << 8 : 0); }
  BGSProjectile* FireProjectileFromSource();
  MagicTarget* FindPickTarget(NiPoint3& atargetLocation, TESObjectCELL** apTargetCell, bhkPickData& arPickData);
  bool FireProjectile(EffectItem* apEffect, const NiPoint3& arLocation, const bhkPickData* apPickData);
public:
  void DoExplosion(const NiPoint3& arLocation, TESObjectCELL* apCell, MagicItem* apSpell, EffectItem* apEffect, BSScrapArray<NiPointer<TESObjectREFR> >& arTargets);
  BSTArray<uint64_t, BSTArrayHeapAllocator> hSounds;
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hDesiredTarget;
  unsigned int pad024;
  MagicItem* pCurrentSpell;
  int eState;
  float fCastingTimer;
  float fCurrentSpellCost;
  float fMagnitudeOverride;
  float fNextTargetUpdate;
  float fProjectileTimer;
};
bool MagicCaster::FindTargets(float afEffectivenessMult, unsigned int& aruiTargetCount, TESBoundObject* apSource, bool abLoadCast, bool abAdjustOnlyHostileEffectiveness)
{
  ScopedCollisionLayer collisionLayer(92);
  bhkPickData pickOutput;
  MagicItem* pspell = pCurrentSpell;
  if (!pspell)
    return false;
  eState = 6;
  if (pspell->GetDelivery() == MagicSystem::AIMED && pspell->GetCastingType() != 2)
  {
    FireProjectileFromSource();
    FinishCast();
    return true;
  }
  bool bresult = true;
  Actor* pcasterActor = 0;
  TESObjectREFR* pcasterRef = GetCasterStatsObject(&pcasterActor);
  NiPoint3 explosionLocation;
  TESObjectCELL* pexplosionCell = 0;
  TESObjectREFR* plocationRef = pcasterRef;
  if (!plocationRef)
    plocationRef = GetCasterStatsObject(0);
  NiNode* pmagicNode = GetMagicNode();
  if (pmagicNode)
    explosionLocation = pmagicNode->kWorldTranslate;
  else if (plocationRef)
    explosionLocation = plocationRef->kLocation;
  if (pcasterRef)
    pexplosionCell = pcasterRef->pParentCell;
  MagicItemDataCollector dc(*pspell);
  pspell->Traverse(dc);
  EffectItem* pcontrollingEffect = dc.pControllingEffect;
  TESObjectREFR* ptarget = 0;
  BSScrapArray<NiPointer<TESObjectREFR> > SecondaryTargetsA(4);
  bool bsummon = false;
  switch (pspell->GetDelivery())
  {
  case MagicSystem::SELF:
    {
      NiPointer<TESObjectREFR> spdesiredTarget;
      BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hdesiredTarget = hDesiredTarget;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hdesiredTarget, spdesiredTarget);
      if (pcasterActor || spdesiredTarget)
      {
        Actor* pdesiredActor = spdesiredTarget ? ((spdesiredTarget->cFormType == 0x41) ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spdesiredTarget)) : 0) : 0;
        ptarget = pdesiredActor ? pdesiredActor : pcasterActor;
        TESObjectREFR* psourceRef = spdesiredTarget;
        if (pcasterActor)
          psourceRef = pcasterRef;
        if (dc.pExplosionEffect && dc.pExplosionEffect->pEffectSetting->pExplosion && psourceRef)
        {
          TESObjectCELL* pcell = psourceRef->pParentCell;
          explosionLocation.x = psourceRef->kLocation.x;
          explosionLocation.y = psourceRef->kLocation.y;
          pexplosionCell = pcell;
          explosionLocation.z = psourceRef->kLocation.z;
          Actor* pheightActor = pcasterActor;
          if (!pheightActor)
            pheightActor = (spdesiredTarget->cFormType == 0x41) ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spdesiredTarget)) : 0;
          if (pheightActor)
          {
            float fmult = dc.pExplosionEffect->pEffectSetting->pExplosion->fUnk130;
            explosionLocation.z += pheightActor->GetHeight() * fmult;
          }
        }
      }
    }
    break;
  case MagicSystem::TOUCH:
    {
      MagicTarget* ptouchTarget = FindTouchTarget();
      if (ptouchTarget)
      {
        NiPointer<Actor> sptargetActor(ptouchTarget->GetTargetAsActor());
        if (sptargetActor)
        {
          ptarget = sptargetActor;
          if (!pexplosionCell)
          {
            TESObjectCELL* pcell = sptargetActor->pParentCell;
            explosionLocation.x = sptargetActor->kLocation.x;
            explosionLocation.y = sptargetActor->kLocation.y;
            pexplosionCell = pcell;
            explosionLocation.z = sptargetActor->kLocation.z;
          }
        }
      }
    }
    break;
  case MagicSystem::TARGET_ACTOR:
    {
      NiPointer<TESObjectREFR> spdesiredTarget;
      BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hdesiredTarget = hDesiredTarget;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hdesiredTarget, spdesiredTarget);
      if (!spdesiredTarget)
      {
        MagicTarget* ppickTarget = FindPickTarget(explosionLocation, &pexplosionCell, pickOutput);
        if (ppickTarget)
        {
          spdesiredTarget = ppickTarget->GetTargetAsActor();
          if (spdesiredTarget)
          {
            explosionLocation = spdesiredTarget->kLocation;
            ptarget = spdesiredTarget;
          }
        }
      }
      else
      {
        explosionLocation = spdesiredTarget->kLocation;
        ptarget = spdesiredTarget;
      }
    }
    break;
  case MagicSystem::TARGET_LOCATION:
    if (pcasterActor && pcasterActor == TESObjectREFR::pPlayerRefr)
    {
      FindPickTarget(explosionLocation, &pexplosionCell, pickOutput);
      bresult = !pickOutput.bPickFailed && pickOutput.HasHit();
      if (!bresult)
        break;
    }
    if (pcasterActor && pcontrollingEffect && pcontrollingEffect->GetEffectSetting()->GetAreaUsesNavmesh())
    {
      bool blargeActor = dc.bLargeActor;
      float factorRadius = blargeActor ? fMagicTargetLocationExtraLargeActorRadius_uValue_str : fMagicTargetLocationNormalActorRadius_uValue_str;
      NiPoint3 navmeshLocation = explosionLocation;
      BSPathingLocation explosionPathingLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(explosionLocation, pexplosionCell);
      BSTSmartPointer<BSPathingCell> spexplosionCell(explosionPathingLoc.GetCell());
      FindTriangleForLocationFilterCheckDeltaZ filter;
      if (spexplosionCell && BSTSingletonSDMBase_pinstanceS_Pathing->FindClosestPointOnNavmesh(spexplosionCell, explosionLocation, filter, navmeshLocation))
      {
        BSPathingLocation navmeshPathingLoc(navmeshLocation, spexplosionCell);
        BSPathingAvoidNodeArray avoidNodeArray;
        float fsearchRadius = 512.0f;
        Pathing::AddAvoidNodesForActorFunctor addAvoidNodes(avoidNodeArray, *pcasterActor, fsearchRadius);
        ProcessLists* pprocessLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
        bool bcontinue = true;
        for (unsigned int i = 0; i < pprocessLists->uiHighActorCount && bcontinue; ++i)
          bcontinue = addAvoidNodes(pprocessLists->pHighActorHandles[i]);
        BSPathingLocation outLoc;
        NavMeshSearchFitSphere fitSphere;
        if (fitSphere.FindClosestLocationForSphere(navmeshPathingLoc, fsearchRadius, factorRadius, outLoc, &avoidNodeArray, 3, true))
          explosionLocation = outLoc.Location;
        else if (blargeActor)
          bresult = false;
      }
      else if (blargeActor)
      {
        bresult = false;
      }
    }
    if (pspell->HasSummonedActorEffect())
    {
      bsummon = true;
      ptarget = pcasterRef;
    }
    break;
  }
  if (bresult)
  {
    if (dc.pExplosionEffect)
    {
      if (dc.GetExplosionEffect()->GetCastingType() != 2 && dc.GetExplosionEffect()->GetEffectSetting()->eArchetype != 0x23)
      {
        if (!dc.GetExplosionEffect()->GetEffectSetting()->DoesExplosionHandleMagicFindTargets())
        {
          float farea = dc.fExplosionArea;
          bool bignoreLOS = pspell->IgnoresLineOfSight();
          if (farea != 0.0f)
          {
            farea *= fMagicUnitsPerFoot_uValue_str;
            BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorsWithinRangeOfPointFilter(explosionLocation, farea, SecondaryTargetsA, ActorTargetCheck(explosionLocation, GetCasterAsActor(), bignoreLOS));
          }
        }
        DoExplosion(explosionLocation, pexplosionCell, pspell, dc.pExplosionEffect, SecondaryTargetsA);
      }
    }
    aruiTargetCount = 0;
    if (ptarget || SecondaryTargetsA.size)
    {
      unsigned int uiEffectCount = pspell->listOfEffects.size;
      if (pspell->cFormType == 0x21)
        uiEffectCount = 1;
      MagicTarget* pmagicTarget = ptarget ? ptarget->GetMagicTarget() : 0;
      {
        MagicTarget::ResultsCollector collector(pmagicTarget, pcasterActor, pspell);
        for (unsigned int i = 0; i < uiEffectCount; ++i)
        {
          EffectItem* peffect = pspell->listOfEffects[i];
          if (peffect->GetArea() > 0 && peffect->pEffectSetting->eArchetype != 0x23)
          {
            float funitsPerFoot = fMagicUnitsPerFoot_uValue_str;
            FindTargetsInAreaFunctor visitor(this, 0, peffect, pcontrollingEffect, pspell, apSource, afEffectivenessMult, explosionLocation, 0, abLoadCast, abAdjustOnlyHostileEffectiveness, bsummon, false);
            float fareaUnits = peffect->GetArea() * funitsPerFoot;
            visitor.fAreaSquared = fareaUnits * fareaUnits;
            visitor.pCasterActor = GetCasterAsActor();
            SecondaryTargetsA.ForEach(visitor);
            aruiTargetCount = visitor.uiTargetCount;
          }
          else if (ptarget)
          {
            NiPointer<Actor> sptargetActor(ptarget->cFormType == 0x41 ? static_cast<Actor*>(ptarget) : 0);
            if (pmagicTarget)
            {
              if (!bsummon || (pcasterActor == sptargetActor && EffectArchetypes::GetAssociatedFormType(static_cast<EffectArchetypes::ArchetypeID>(peffect->pEffectSetting->eArchetype)) == 0x2d)
                || (pcasterActor != sptargetActor && EffectArchetypes::GetAssociatedFormType(static_cast<EffectArchetypes::ArchetypeID>(peffect->pEffectSetting->eArchetype)) != 0x2d))
              {
                MagicCaster::PostCreationCallback callback(*this, abLoadCast, peffect, pcontrollingEffect, afEffectivenessMult, abAdjustOnlyHostileEffectiveness, bsummon, explosionLocation, 0);
                float feffectMagnitude = peffect->GetMagnitude();
                float fmagnitude = fMagnitudeOverride == 0.0f ? feffectMagnitude : fMagnitudeOverride;
                MagicTarget::AddTargetData data(pcasterActor, GetCastingSource(), pspell, peffect, apSource, fmagnitude, NiPoint3::ZERO, &collector);
                data.pCallback = &callback;
                data.bDualCast = GetIsDualCasting();
                if (pmagicTarget->AddTarget(data))
                  ++aruiTargetCount;
              }
            }
          }
          if (pspell->GetSpellType() == 8)
            break;
        }
      }
      SecondaryTargetsA.Clear();
      if (pspell->GetSpellType() == 7 && pcasterActor)
        pcasterActor->CheckAddiction(reinterpret_cast<AlchemyItem*>(pspell));
    }
    for (unsigned int i = 0; bresult && i < dc.ProjectileEffects.size; ++i)
      bresult = FireProjectile(dc.ProjectileEffects[i], explosionLocation, &pickOutput);
    if (pspell->GetCastingType() != 2)
      FinishCast();
  }
  return bresult;
}

// @f4-second-body 0x140c68790
BSContainer::ForEachResult MagicCaster::FindTargetsInAreaFunctor::operator()(TESObjectREFR* apRef)
{
  NiPointer<Actor> spactor((apRef->cFormType == 0x41) ? static_cast<Actor*>(apRef) : 0);
  MagicTarget* pmagicTarget = apRef->GetMagicTarget();
  bool bisCaster = spactor && spactor == pCasterActor;
  if (pmagicTarget && !bisCaster && pmagicTarget != pIgnoredTarget && (!spactor || (spactor->Get3D() && !spactor->GetGhost())))
  {
    if (bIgnoreDistance || apRef->GetDistanceSqFromPoint(*pLocation) <= fAreaSquared)
    {
      float feffectMagnitude = pEffect->GetMagnitude();
      float fmagnitude = pCaster->fMagnitudeOverride == 0.0f ? feffectMagnitude : pCaster->fMagnitudeOverride;
      PostCreationCallback callback(*pCaster, bLoadCast, pEffect, pControllingEffect, fEffectivenessMult, bAdjustOnlyHostileEffectiveness, bSummon, *pLocation, pProjectile);
      MagicTarget::AddTargetData data(pCasterActor, pCaster->GetCastingSource(), pSpell, pEffect, pSource, fmagnitude, NiPoint3::ZERO, 0);
      data.bAreaTarget = true;
      data.pCallback = &callback;
      data.kExplosionLocation = *pLocation;
      data.bDualCast = pCaster->GetIsDualCasting();
      if (pmagicTarget->AddTarget(data))
        ++uiTargetCount;
      if (pEffect->GetArea() > 0 && pCaster->CheckWillKill(apRef, pSpell) && spactor)
        pCaster->ExplodeActor(spactor, spactor->kLocation, pEffect);
    }
  }
  return BSContainer::CONTINUE;
}

// Q14: a matrix entry read and written as one SIMD value
inline DirectX::XMVECTOR LoadEntry(const NiPoint4& arEntry)
{
  return DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A*>(&arEntry));
}

inline void StoreEntry(NiPoint4& arEntry, DirectX::FXMVECTOR aValue)
{
  DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A*>(&arEntry), aValue);
}

// Q14: a matrix row in one SIMD register, with the few operations a rotation needs
struct NiSimd
{
  NiSimd(DirectX::XMVECTOR aValue) : m(aValue) {}
  DirectX::XMVECTOR m;
};

inline NiSimd LoadRow(const NiPoint4& arRow)
{
  return NiSimd(LoadEntry(arRow));
}

inline void StoreRow(NiPoint4& arRow, NiSimd aValue)
{
  StoreEntry(arRow, aValue.m);
}

inline NiSimd SplatX(NiSimd aValue)
{
  return NiSimd(DirectX::XMVectorSplatX(aValue.m));
}

inline NiSimd SplatY(NiSimd aValue)
{
  return NiSimd(DirectX::XMVectorSplatY(aValue.m));
}

inline NiSimd SplatZ(NiSimd aValue)
{
  return NiSimd(DirectX::XMVectorSplatZ(aValue.m));
}

inline NiSimd operator*(NiSimd aLeft, NiSimd aRight)
{
  return NiSimd(DirectX::XMVectorMultiply(aLeft.m, aRight.m));
}

inline NiSimd operator+(NiSimd aLeft, NiSimd aRight)
{
  return NiSimd(DirectX::XMVectorAdd(aLeft.m, aRight.m));
}

inline NiSimd GetRow(const NiMatrix3& arMatrix, unsigned int auiRow)
{
  return LoadRow(arMatrix.m_pEntry[auiRow]);
}

inline NiSimd GetRow(const DirectX::XMMATRIX& arMatrix, unsigned int auiRow)
{
  return NiSimd(arMatrix.r[auiRow]);
}

inline NiSimd IdentityRow(unsigned int auiRow)
{
  return NiSimd(DirectX::XMMatrixIdentity().r[auiRow]);
}

inline void SetRow(NiMatrix3& arMatrix, unsigned int auiRow, NiSimd aValue)
{
  StoreRow(arMatrix.m_pEntry[auiRow], aValue);
}

inline void SetRows(NiMatrix3& arMatrix, NiSimd aRow0, NiSimd aRow1, NiSimd aRow2)
{
  SetRow(arMatrix, 0, aRow0);
  SetRow(arMatrix, 1, aRow1);
  SetRow(arMatrix, 2, aRow2);
}

// Q14: the rotation of the negated angle about z, its third row the identity's
inline void NiMatrix3::MakeZRotation(float fAngle)
{
  const float fNegated = -fAngle;
  DirectX::XMMATRIX kRotation;
  kRotation = DirectX::XMMatrixRotationZ(fNegated);
  SetRows(*this, GetRow(kRotation, 0), GetRow(kRotation, 1), IdentityRow(2));
}

// Q14: the rotation of the negated angle about x, its first row the identity's
inline void NiMatrix3::MakeXRotation(float fAngle)
{
  const float fNegated = -fAngle;
  DirectX::XMMATRIX kRotation;
  kRotation = DirectX::XMMatrixRotationX(fNegated);
  SetRows(*this, IdentityRow(0), GetRow(kRotation, 1), GetRow(kRotation, 2));
}

// Q14: value with the signs of sign
inline hkQuadFloat32 CopySign(const hkQuadFloat32& value, const hkQuadFloat32& sign)
{
  const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(sign), 31), 31);
  return _mm_xor_ps(value, _mm_castsi128_ps(mask));
}

// Q14: the reciprocal of a, the largest float with the sign of the component where a component is zero
// (the estimate and its one refinement read a copy of a, as Havok's own setReciprocal does)
inline void SetInverse(hkVector4f& inv, hkVector4fParameter a, hkVector4fParameter zero)
{
  const hkVector4fComparison equalsZero = a.equal(zero);
  hkVector4f aNonZero = a;
  const hkQuadFloat32 e = hkMath::quadReciprocal(aNonZero.m_quad);
  const hkQuadFloat32 huge = CopySign(_mm_set_ps1(3.40282e+38f), a.m_quad);
  inv.m_quad = hkVector4_AdvancedInterface::quadSelect(equalsZero.m_mask, huge, e);
}

// Q14: the direction with the fraction in w and exact zeros, and its reciprocal, which keeps the signs of x, y and z as
// a mask in w
inline void SetRayDirection(hkcdRay& ray, hkVector4fParameter source, hkSimdFloat32Parameter maxFraction)
{
  hkVector4f direction;
  direction.setXYZ_W(source, maxFraction);
  hkVector4f zero;
  zero.setZero();
  direction.zeroIfTrue(direction.equal(zero));
  hkVector4f inv;
  SetInverse(inv, direction, zero);
  inv.setInt24W(direction.greaterEqual(zero).getMask<hkVector4ComparisonMask::MASK_XYZ>());
  ray.m_direction = direction;
  ray.m_invDirection = inv;
}

inline void SetRayOriginDirection(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter source, hkSimdFloat32Parameter maxFraction)
{
  SetRayDirection(ray, source, maxFraction);
  ray.m_origin = start;
}

// a length in game units, in Havok units
inline float ToHavok(float afValue)
{
  return afValue * fBS2HkScaleSC_MagicCaster;
}

inline void NiPointToHavok(const NiPoint3& arPoint, hkVector4f& arResult)
{
  arResult(0) = ToHavok(arPoint.x);
  arResult(1) = ToHavok(arPoint.y);
  arResult(2) = ToHavok(arPoint.z);
  arResult(3) = 0.0f;
}

inline void NiDirectionToHavok(const NiPoint3& arDirection, hkVector4f& arResult)
{
  arResult(0) = arDirection.x;
  arResult(1) = arDirection.y;
  arResult(2) = arDirection.z;
  arResult(3) = 0.0f;
}

// Q14: a row times the three rows of a matrix
inline NiSimd TransformRow(NiSimd aRow, const NiMatrix3& arMatrix)
{
  return SplatX(aRow) * GetRow(arMatrix, 0) + SplatY(aRow) * GetRow(arMatrix, 1) + SplatZ(aRow) * GetRow(arMatrix, 2);
}

inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
  NiMatrix3 kResult;
  SetRow(kResult, 0, TransformRow(GetRow(mat, 0), *this));
  SetRow(kResult, 1, TransformRow(GetRow(mat, 1), *this));
  SetRow(kResult, 2, TransformRow(GetRow(mat, 2), *this));
  return kResult;
}

// @f4-second-body 0x140c67d60
MagicTarget* MagicCaster::FindPickTarget(NiPoint3& atargetLocation, TESObjectCELL** apTargetCell, bhkPickData& arPickData)
{
  MagicTarget* ptarget = 0;
  MagicItem* pspell = GetCurrentSpell();
  Actor* pcaster = GetCasterAsActor();
  if (pcaster)
  {
    if (pcaster == TESObjectREFR::pPlayerRefr && GetMagicNode())
    {
      Actor* pactor = 0;
      if (pspell && pspell->GetDelivery() == MagicSystem::TARGET_ACTOR)
      {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sppickRef(BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef());
        if (sppickRef)
          pactor = sppickRef->IsActor() ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sppickRef)) : 0;
      }
      if (pactor)
      {
        atargetLocation = pactor->GetLocation();
        *apTargetCell = pactor->GetParentCell();
        ptarget = pactor->GetMagicTarget();
      }
      else
      {
        arPickData.SetFilter(CFilter(L_SPELL, pPlayer->GetCollisionFilter().GetGroup(), P_OTHER));
        NiPoint3 startPos = GetMagicNode()->GetWorldTranslate() + NiTransform_PlayerAdjust;
        float flength = pspell ? pspell->GetRange() : 0.0f;
        BGSObjectInstance spellInstance(pspell, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_SPELL_RANGE, pcaster, &spellInstance, &flength);
        if (!(flength > 0.0f))
          flength = 5000.0f;
        else
          flength *= fMagicUnitsPerFoot.Float();
        NiPoint3 dir(0.0f, flength, 0.0f);
        NiMatrix3 playerRot;
        playerRot.MakeZRotation(pPlayer->GetHeading());
        NiMatrix3 rotMod;
        rotMod.MakeXRotation(pPlayer->GetLooking());
        dir = playerRot * rotMod * dir;
        float fpickLength = dir.UnitizeGetLength() * fBS2HkScaleSC_MagicCaster;
        hkVector4f rayDirection;
        NiDirectionToHavok(dir, rayDirection);
        hkVector4f rayStart;
        NiPointToHavok(startPos, rayStart);
        SetRayOriginDirection(arPickData.GetRay(), rayStart, rayDirection, hkSimdFloat32(fpickLength));
        TESObjectCELL* pcell = pPlayer->GetParentCell();
        NiAVObject* ppicked = pcell->Pick(arPickData);
        if (ppicked)
        {
          TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(ppicked);
          if (pref)
          {
            NiPointer<TESObjectREFR> sppickRef(pref);
            Actor* ptargetActor = pref->IsActor() ? static_cast<Actor*>(pref) : 0;
            if (ptargetActor)
            {
              atargetLocation = pref->GetLocation();
              ptarget = ptargetActor->GetMagicTarget();
              *apTargetCell = ptargetActor->GetParentCell();
            }
            else
            {
              HK2NI_NiPoint3(atargetLocation, arPickData.GetHitPosition());
              *apTargetCell = pref->GetParentCell();
            }
          }
          else
          {
            HK2NI_NiPoint3(atargetLocation, arPickData.GetHitPosition());
            if (pPlayer->GetInterior())
            {
              *apTargetCell = pPlayer->GetParentCell();
            }
            else
            {
              TESWorldSpace* pworld = pPlayer->GetWorldSpace();
              *apTargetCell = pworld ? pworld->GetCellFromWorldCoord(atargetLocation) : pPlayer->GetParentCell();
            }
          }
        }
        else
        {
          // Q14: explicit clear on a missed ray, although the result is still 0 here
          ptarget = 0;
        }
      }
    }
    else if (pcaster->GetCombatController())
    {
      BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > sptarget(pcaster->GetCombatController()->GetAimTarget(GetAimTargetID()));
      if (sptarget)
      {
        Actor* ptargetActor = sptarget;
        atargetLocation = ptargetActor->GetLocation();
        *apTargetCell = ptargetActor->GetParentCell();
        ptarget = ptargetActor->GetMagicTarget();
      }
      else
      {
        // Q14: explicit clear on a failed handle lookup, although the result is still 0 here
        ptarget = 0;
      }
    }
  }
  return ptarget;
}
