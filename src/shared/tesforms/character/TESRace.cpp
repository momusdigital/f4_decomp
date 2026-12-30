// Functions of shared/tesforms/character/TESRace in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <type_traits>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray_inst.h"
#include <stddef.h>
#include <malloc.h>
#include <string.h>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>
#include <emmintrin.h>
#include "shared/ChainTarget.h"
#include "shared/DispatchSink.h"
#include "shared/DispatchView.h"
#include "shared/Dispatcher.h"
#include "shared/FixedString.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/Member8_Object.h"
#include "shared/OwnedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/SearchValue.h"
#include "shared/VtableObject.h"
#include "SEX.h"
#include "shared/QueuedFile.h"
#include "IKeywordFormBase.h"
#include "BSTSingletonImplicit.h"
#include "shared/Output.h"
#include "shared/BGSPreloadable.h"
#include "shared/ObjectData.h"
#include "shared/BGSLocalizedString.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSHeadPart.h"
#include "types/BGSColorForm.h"
#include "types/TESActorBaseData.h"
#include "types/BGSMovementType.h"
#include "types/TESFullName.h"
#include "types/TESDescription.h"
#include "enums/BGSBodyPartDefs.h"
#include "enums/BSContainer.h"

// @f4 0x1405fd050  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRace_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESRace_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESRace_lambda_3917b636_operator_call

// @f4 0x1405fd0a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRace_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESRace_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESRace_lambda_4b841932_operator_call

// @f4 0x1405fd110  bsmain/Setting.h:704
namespace ns_TESRace_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TESRace_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
{
    if (apSetting != NULL) {
        void* a = apSetting;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_TESRace_lambda_b4f61d57_operator_call

// @f4 0x1405fd170  bsmain/Setting.h:728
namespace ns_TESRace_lambda_8070c6ed_operator_call {
// TESRace_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t TESRace_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESRace_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESRace_lambda_8070c6ed_operator_call

// @f4 0x1405fd1b0  shared/tesforms/character/TESRace.cpp:427
namespace ns_RACE_DATA_LoadFrom {
struct ScrapStreamer
{
    const unsigned char* BufferA;
    const unsigned char* bufferEnd;
    const unsigned char* pLoc;
    uint16_t usVersion;

    inline void ReadBytes(void* buffer, uint32_t size)
    {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *pLoc;
            ++pLoc;
        }
    }

    void ReadFormID(uint32_t& formID)
    {
        ReadBytes(&formID, sizeof(formID));
    }
};

struct RACE_DATA
{
    unsigned char header[8];
    unsigned char extendedHeader[24];
    unsigned char coreData[24];
    unsigned char extendedFlags[4];
    unsigned char coreTail[8];
    unsigned char attributes[64];
    unsigned char attributeFlags[2];
    uint64_t additionalForms[3];
    unsigned char additionalFlags[6];
    uint64_t baseForms[3];
    unsigned char baseFlags[6];
    uint64_t pExplosion;
    uint64_t neighboringForms[2];
    unsigned char trailingFlags[6];
    uint64_t pSubsegmentExplosion;
    unsigned char extension[4];
    unsigned char finalExtension[4];

    void RACE_DATA_LoadFrom(ScrapStreamer* reader);
};

void RACE_DATA::RACE_DATA_LoadFrom(ScrapStreamer* reader)
{
    reader->ReadBytes(header, 4);
    reader->ReadBytes(header + 4, 4);
    if (reader->usVersion < 109) {
        reader->pLoc += 8;
    } else {
        reader->ReadBytes(extendedHeader, 4);
        reader->ReadBytes(extendedHeader + 4, 4);
        reader->ReadBytes(extendedHeader + 8, 4);
        reader->ReadBytes(extendedHeader + 12, 4);
        reader->ReadBytes(extendedHeader + 16, 4);
        reader->ReadBytes(extendedHeader + 20, 4);
    }

    reader->ReadBytes(coreData, 4);
    reader->ReadBytes(coreData + 4, 4);
    reader->ReadBytes(coreData + 8, 4);
    reader->ReadBytes(coreData + 12, 4);
    reader->ReadBytes(coreData + 16, 4);
    reader->ReadBytes(coreData + 20, 4);
    reader->ReadBytes(coreTail, 4);
    reader->ReadBytes(coreTail + 4, 4);
    if (reader->usVersion >= 124)
        reader->ReadBytes(extendedFlags, 4);
    if (reader->usVersion < 89)
        reader->pLoc += 12;
    reader->ReadBytes(attributes, 4);
    reader->ReadBytes(attributes + 4, 4);
    reader->ReadBytes(attributes + 8, 4);
    reader->ReadBytes(attributes + 12, 4);
    reader->ReadBytes(attributes + 16, 4);
    reader->ReadBytes(attributes + 20, 4);
    reader->ReadBytes(attributes + 24, 4);
    reader->ReadBytes(attributes + 28, 4);
    reader->ReadBytes(attributes + 32, 4);
    reader->ReadBytes(attributes + 36, 4);
    reader->ReadBytes(attributes + 40, 4);
    reader->ReadBytes(attributes + 44, 4);
    reader->ReadBytes(attributes + 48, 4);
    reader->ReadBytes(attributes + 52, 4);
    reader->ReadBytes(attributes + 56, 4);
    reader->ReadBytes(attributes + 60, 4);
    reader->ReadBytes(attributeFlags, 2);

    if (reader->usVersion >= 83) {
        reader->ReadBytes(baseFlags, 4);
        reader->ReadBytes(baseFlags + 4, 1);
        reader->ReadBytes(baseFlags + 5, 1);
        reader->ReadBytes(trailingFlags, 4);
        reader->ReadBytes(trailingFlags + 4, 1);
        reader->ReadBytes(trailingFlags + 5, 1);
        uint32_t baseID1, baseID2, baseID3, uiExplosion, uiExplosionGenericDebris, uiExplosionImpactDataSet;
        reader->ReadFormID(baseID1);
        reader->ReadFormID(baseID2);
        reader->ReadFormID(baseID3);
        reader->ReadFormID(uiExplosion);
        reader->ReadFormID(uiExplosionGenericDebris);
        reader->ReadFormID(uiExplosionImpactDataSet);
        baseForms[0] = baseID1;
        baseForms[1] = baseID2;
        baseForms[2] = baseID3;
        pExplosion = uiExplosion;
        neighboringForms[0] = uiExplosionGenericDebris;
        neighboringForms[1] = uiExplosionImpactDataSet;
    }

    if (reader->usVersion >= 96) {
        reader->ReadBytes(additionalFlags, 4);
        reader->ReadBytes(additionalFlags + 4, 1);
        reader->ReadBytes(additionalFlags + 5, 1);
        uint32_t additionalID1, additionalID2, additionalID3;
        reader->ReadFormID(additionalID1);
        reader->ReadFormID(additionalID2);
        reader->ReadFormID(additionalID3);
        additionalForms[0] = additionalID1;
        additionalForms[1] = additionalID2;
        additionalForms[2] = additionalID3;
    }

    if (reader->usVersion >= 118) {
        uint32_t formID;
        reader->ReadFormID(formID);
        pSubsegmentExplosion = formID;
    }
    if (reader->usVersion >= 98)
        reader->ReadBytes(extension, 4);
    if (reader->usVersion >= 101)
        reader->ReadBytes(finalExtension, 4);
}
}   // namespace ns_RACE_DATA_LoadFrom

// @f4 0x1405fde60  shared/tesforms/character/TESRace.cpp:198
namespace ns_TESRace_ctor {
// TESRace and its component bases are named by their RTTI vtables.
class TESForm;
class TESDescription;
class TESSpellList;
class BGSSkinForm;
class BGSBipedObjectForm;
class BaseFormComponent;
class BGSAttackDataForm;
class BSFixedString;

void TESForm_ctor(TESForm*) throw();
void TESDescription_ctor(TESDescription*) throw();
void TESSpellList_ctor(TESSpellList*) throw();
void BGSSkinForm_ctor(BGSSkinForm*) throw();
void BGSBipedObjectForm_ctor(BGSBipedObjectForm*) throw();
void BGSKeywordForm_ctor(BaseFormComponent*) throw();
void BGSAttackDataForm_ctor(BGSAttackDataForm*) throw();
void BGSLocalizedString_ctor(BSFixedString*) throw();
void BSFixedString_ctor(BSFixedString*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() throw() { TESForm_ctor(this); }
    virtual void InitializeForm() = 0;
protected:
    unsigned char formState[0x12];
    uint8_t formType;
    unsigned char formTail[5];
};

class BSFixedString {
public:
    BSFixedString() throw() { BSFixedString_ctor(this); }
    struct EmptyName {};
    BSFixedString(EmptyName) throw() { BGSLocalizedString_ctor(this); }
private:
    const char* data;
};

class TESFullName {
public:
    TESFullName() throw() : name(BSFixedString::EmptyName()) {}
    virtual const char* GetName();
private:
    BSFixedString name;
};

class __declspec(novtable) TESDescription {
public:
    TESDescription() throw() { TESDescription_ctor(this); }
    virtual void Describe() = 0;
private:
    unsigned char descriptionState[0x10];
};

class __declspec(novtable) TESSpellList {
public:
    TESSpellList() throw() { TESSpellList_ctor(this); }
    virtual void InitializeSpells() = 0;
private:
    void* spells;
};

class TESObjectARMO;
class __declspec(novtable) BGSSkinForm {
public:
    BGSSkinForm() throw() { BGSSkinForm_ctor(this); }
    virtual void InitializeSkin() = 0;
private:
    TESObjectARMO* skin;
};

class __declspec(novtable) BGSBipedObjectForm {
public:
    BGSBipedObjectForm() throw() { BGSBipedObjectForm_ctor(this); }
    virtual void InitializeBiped() = 0;
private:
    uint32_t bipedFlags;
};

class __declspec(novtable) IKeywordFormBase {
public:
    virtual bool HasKeyword(const void*) = 0;
private:
    unsigned char keywordState[0x10];
};

class __declspec(novtable) BaseFormComponent {
public:
    BaseFormComponent() throw() { BGSKeywordForm_ctor(this); }
    virtual void InitializeKeywords() = 0;
};

class BGSAttackDataMap;
class __declspec(novtable) BGSAttackDataForm {
public:
    BGSAttackDataForm() throw() { BGSAttackDataForm_ctor(this); }
    virtual void InitializeAttacks() = 0;
private:
    BGSAttackDataMap* attackData;
};

class __declspec(novtable) BGSPropertySheet {
public:
    BGSPropertySheet() throw() : properties(0) {}
    virtual void InitializeProperties() = 0;
private:
    void* properties;
};


class __declspec(novtable) Model_TESModel_ctor {
public:
    Model_TESModel_ctor() throw();
    virtual void LoadModel();
private:
    unsigned char modelState[0x28];
};

class BGSTextureModel : public Model_TESModel_ctor {
public:
    void LoadModel();
};

class BGSBehaviorGraphModel : public Model_TESModel_ctor {
public:
    void LoadModel();
};

class BGSSoundTagComponent {
public:
    BGSSoundTagComponent() throw();
private:
    void* soundTag;
};

class RaceData_BGSAttachParentArray_ctor {
public:
    RaceData_BGSAttachParentArray_ctor() throw();
private:
    unsigned char raceData[0x18];
};

class RaceData_TESTexture_ctor {
public:
    RaceData_TESTexture_ctor() throw();
private:
    unsigned char raceData[0x10];
};

class RaceArray {
    class Allocator_BSTArrayHeapAllocator_ctor : public BSTArrayHeapAllocator {
    public:
        Allocator_BSTArrayHeapAllocator_ctor() throw();
    };
    class Count_BSTArrayBase_ctor : public BSTArrayBase {
    public:
        Count_BSTArrayBase_ctor() throw();
    };

    Allocator_BSTArrayHeapAllocator_ctor allocator;
    Count_BSTArrayBase_ctor count;
};

extern const char BSTScatterTableKernel_deadbeef_Slider[];

#pragma pack(push, 4)
struct RaceBehaviorDefaults {
    uint32_t flags[3];
    const char* behaviorName;
    unsigned char behaviorState[8];
    void* resolvedBehavior;

    RaceBehaviorDefaults() throw()
    {
        behaviorName = BSTScatterTableKernel_deadbeef_Slider;
        flags[0] = 0;
        flags[1] = 0;
        flags[2] = 0;
        resolvedBehavior = 0;
    }
};
#pragma pack(pop)

// The keyword interface is represented as a separate base to preserve the RTTI subobject layout.
class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList,
                public BGSSkinForm, public BGSBipedObjectForm, public BaseFormComponent, public IKeywordFormBase,
                public BGSAttackDataForm, public BGSPropertySheet, public BGSPreloadable {
public:
    TESRace() throw();
    void InitializeForm();
    void Describe();
    void InitializeSpells();
    void InitializeSkin();
    void InitializeBiped();
    void InitializeKeywords();
    bool HasKeyword(const void*);
    void InitializeAttacks();
    void InitializeProperties();
    void Preload();

private:
    Model_TESModel_ctor skeletonModels[2];
    Model_TESModel_ctor bodyModels[2];
    unsigned char modelOverrides[0x108];
    BGSTextureModel textureModels[2];
    BGSBehaviorGraphModel behaviorGraphs[2];
    BSFixedString firstModelNames[2];

    BSFixedString secondModelNames[2];
    unsigned char secondModelState[0x18];
    BGSSoundTagComponent soundTag;
    RaceData_BGSAttachParentArray_ctor soundData;
    BSFixedString firstRaceName;
    unsigned char raceStateA[0x30];
    BSFixedString secondRaceNames[32];
    unsigned char raceStateB[0x100];
    RaceArray firstRaceArray;
    unsigned char raceStateC[0x28];
    RaceArray secondRaceArray;
    RaceArray thirdRaceArray;
    unsigned char raceStateD[0xc];
    RaceBehaviorDefaults behaviorDefaults;
    unsigned char raceStateF[0x40];
    RaceData_TESTexture_ctor firstBehaviorData;
    RaceData_TESTexture_ctor secondBehaviorData;
};

extern const char BSTScatterTableKernel_deadbeef_Slider[];
void TESRace_InitializeData(TESRace*) throw();

// src: RTTI for the derived and component classes.
TESRace::TESRace() throw()

{
    enum { kRaceFormType = 0x11 };
    formType = kRaceFormType;
    TESRace_InitializeData(this);
}
}   // namespace ns_TESRace_ctor

// @f4 0x1405fe3f0  shared/tesforms/character/TESRace.cpp:2210
namespace ns_TESRace_GetModelLength {

class TESModel
{
public:
    virtual void Slot00();
    BSFixedString name;             // 0x08
    char pad10[0x30 - 0x10];
};


class TESRace
{
public:
    unsigned int GetModelLength(SEX aeSex) const;

    char pad00[0xc0];
    TESModel pSkeletonModel[2];     // 0xc0
};

// src: PC_PDB_2019 0x1405fe3f0
unsigned int TESRace::GetModelLength(SEX aeSex) const
{
    const TESModel* model = &pSkeletonModel[aeSex];
    if (model->name.QLength() == 0)
        model = &pSkeletonModel[0];
    if (model)
        return model->name.QLength();
    return 0;
}
}   // namespace ns_TESRace_GetModelLength

// @f4 0x1405fe450  shared/tesforms/character/TESRace.cpp:2220
namespace ns_TESRace_GetModel {
struct TESModel
{
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
#ifdef __clang__
    virtual const char* Apply();
#else
    virtual int Apply();
#endif
    uint8_t pad08[0x28];
};

int BSFixedString_QLength(void* text);

struct TESRace
{
    TESModel entries[8];

#ifdef __clang__
    const char* TESRace_GetModel(int index, bool alt)
        __asm__("?TESRace_GetModel@TESRace@ns_TESRace_GetModel@@QEAAHH_N@Z");
#else
    int TESRace_GetModel(int index, bool alt);
#endif
};

#ifdef __clang__
const char* TESRace::TESRace_GetModel(int aeSex, bool abChargen)
#else
int TESRace::TESRace_GetModel(int aeSex, bool abChargen)
#endif
{
    int64_t i = aeSex;
    if (abChargen)
        i += 6;
    else
        i += 4;
    TESModel* entry = &entries[i];
    if (!BSFixedString_QLength((char*)entry + 8))
        entry = &entries[4];
    if (entry)
        return entry->Apply();
    return 0;
}
}   // namespace ns_TESRace_GetModel

// @f4 0x1405fe910  shared/tesforms/character/TESRace.cpp:335
namespace ns_TESRace_ClearData {
class BSFixedString {
  const char *data;

public:
  ~BSFixedString();
};
class TESModel {
public:
  virtual ~TESModel();
  virtual void InitializeData();
  virtual void CopyComponent();
  virtual void ClearData();
  char modelData[40];
};
class BGSEquipSlot;
struct EquipSlotData {
  BGSEquipSlot* equipSlot;
  BSFixedString name;
};
template <class T>
class RaceArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Clear() {
    T *p = static_cast<T *>(data);
    if (p) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i)
        p[i].~T();
      Deallocate();
      size = 0;
    }
  }
};
extern char MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
class RaceHeapObject {
public:
  static void operator delete(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(&MemoryManager_Instance_cbuffer), p, false);
  }
};
class BGSAnimationSubGraphDataSingleton;
extern BGSAnimationSubGraphDataSingleton *BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;
extern void BGSAnimationSubGraphDataSingleton_ClearSubGraphData(BGSAnimationSubGraphDataSingleton *, unsigned);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
class TESRace;
struct RaceEntry {
  TESRace *key;
  void *value;
  RaceEntry *next;
};
extern RaceEntry *TESRace_AllIdleChatterMinMaxMap_pTable;
extern RaceEntry *TESRace_AllIdleChatterMinMaxMap_pTerminator;
extern unsigned TESRace_AllIdleChatterMinMaxMap_uiSize, TESRace_AllIdleChatterMinMaxMap_uiFree;
class TESObjectWEAP;
class TESQuest;
class TESRace {
public:
  struct BodyMorphData : RaceHeapObject {
    ~BodyMorphData();
  };
  struct FaceRelatedData : RaceHeapObject {
    ~FaceRelatedData();
  };
  virtual void ClearData();
  char formHeader[8];
  unsigned formFlags, formID;
  bool IsTemporary() const { return ((formFlags >> 14) & 1) != 0; }
  char components[168];
  TESModel pSkeletonModel[2], pSkeletonChargenModel[2];
  char Data[256];
  float fClampFaceGeoValue, fClampFaceGeoValue2;
  TESModel pBodyTextureModels[2], pBehaviorGraph[2];
  char graphAndVoiceData[64];
  struct AttachArray {
    virtual ~AttachArray();
    virtual void InitializeData();
    virtual void CopyComponent();
    virtual void ClearData();
    char data[16];
  } AttachParents;
  BSFixedString cFormEditorID;
  void *pBloodImpactMaterial, *pDismemberBlood, *pMeatCapTextureSet,
      *pMeatCollarTextureSet;
  void *pCorpseOpenSound, *pCorpseCloseSound;
  BSFixedString cBipedObjectNameA[32];
  void *pBipedObjectConditionA[32];
  RaceArray<EquipSlotData> EquipSlotArray;
  unsigned uiValidEquipTypes;
  TESObjectWEAP* pUnarmedWeapon;
  TESRace *pMorphRace, *pArmorParentRace;
  TESQuest* pDialogueQuest;
  RaceArray<unsigned> SpeedOverrideA;
  RaceArray<BSFixedString> pPhonemeTargetsA;
  char MorphSliders[48];
  void *pBaseMoveTypesA[4];
  FaceRelatedData *pFaceRelatedData[2];
  BodyMorphData *pBodyMorphData[2];
};

// src: PC_PDB_2019 0x1405fe910
void TESRace::ClearData() {
  EquipSlotArray.Clear();
  for (int sex = 0; sex < 2; ++sex) {
    pSkeletonModel[sex].ClearData();
    pSkeletonChargenModel[sex].ClearData();
    pBodyTextureModels[sex].ClearData();
    pBehaviorGraph[sex].ClearData();
    if (pBodyMorphData[sex]) {
      delete pBodyMorphData[sex];
      pBodyMorphData[sex] = 0;
    }
  }
  SpeedOverrideA.Clear();
  pPhonemeTargetsA.Clear();
  pMeatCapTextureSet = 0;
  pMeatCollarTextureSet = 0;
  delete pFaceRelatedData[0];
  pFaceRelatedData[0] = 0;
  delete pFaceRelatedData[1];
  pFaceRelatedData[1] = 0;
  pMorphRace = 0;
  if (!IsTemporary())
    BGSAnimationSubGraphDataSingleton_ClearSubGraphData(BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton, formID);
  AttachParents.ClearData();
  unsigned hash;
  BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(this), 0);
  if (!TESRace_AllIdleChatterMinMaxMap_pTable)
    return;
  RaceEntry *entry = TESRace_AllIdleChatterMinMaxMap_pTable + (hash & (TESRace_AllIdleChatterMinMaxMap_uiSize - 1));
  if (!entry->next)
    return;
  RaceEntry *prev = 0;
  do {
    if (entry->key == this) {
      RaceEntry *next = entry->next;
      if (next == TESRace_AllIdleChatterMinMaxMap_pTerminator) {
        if (prev)
          prev->next = TESRace_AllIdleChatterMinMaxMap_pTerminator;
        entry->next = 0;
      } else {
        entry->next = 0;
        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
        next->next = 0;
      }
      ++TESRace_AllIdleChatterMinMaxMap_uiFree;
      break;
    }
    prev = entry;
    entry = entry->next;
  } while (entry != TESRace_AllIdleChatterMinMaxMap_pTerminator);
}
}   // namespace ns_TESRace_ClearData

// @f4 0x140602910  shared/tesforms/character/TESRace.cpp:3218
namespace ns_TESRace_GetBoneBaseScales {

namespace BGSCharacterMorph
{
    struct BoneBaseScales;
    struct BONE_MODIFIER_MIN_MAX;
}

template <class TKey, class TValue>
struct BSTDefaultScatterTable
{
    unsigned int uiPad;       // 0x00
    unsigned int uiSize;      // 0x04
    unsigned int uiFree;      // 0x08
    unsigned int uiLastFree;  // 0x0c
    void* pSentinel;          // 0x10
    void* pAlloc;             // 0x18
    void* pTable;             // 0x20

    unsigned int size() const { return uiSize - uiFree; }
    bool empty() const { return size() == 0; }
};

template <class TKey, class TValue, template <class, class> class TTable>
class BSTHashMap
{
public:
    unsigned char pad00[0x8];
    TTable<TKey, TValue> Table;  // 0x08

    unsigned int size() const { return Table.size(); }
    bool empty() const { return Table.empty(); }
};

class TESRace : public TESForm
{
public:
    struct BodyMorphData
    {
        BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable> BoneBaseScales;         // 0x00
        BSTHashMap<BSFixedString, BGSCharacterMorph::BONE_MODIFIER_MIN_MAX*, BSTDefaultScatterTable> BoneModifiers;   // 0x30
    };

    unsigned char pad20[0x688];
    BodyMorphData* pBodyMorphData[2];  // 0x6a8
    unsigned char pad6b8[0x20];        // 0x6b8 (size 0x6d8 = 1752)

    // Q14: conditional slot pointer keeps the female-slot null check and subsequent dereference as two loads.
    BodyMorphData* const* GetBodyMorphDataSlot(SEX aeSex) const
    {
        return (aeSex == SEX_MALE || aeSex == SEX_FEMALE) ? &pBodyMorphData[aeSex] : 0;
    }

    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>*
    GetBoneBaseScales(SEX aeSex) const;
};

// src: PC_PDB_2019 0x140602910
BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>*
TESRace::GetBoneBaseScales(SEX aeSex) const
{
    BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales*, BSTDefaultScatterTable>* pRet = 0;

    if (aeSex == SEX_FEMALE)
    {
        if (!*GetBodyMorphDataSlot(aeSex) || (*GetBodyMorphDataSlot(aeSex))->BoneBaseScales.empty())
        {
            aeSex = SEX_MALE;
        }
    }

    if (pBodyMorphData[aeSex])
    {
        pRet = &pBodyMorphData[aeSex]->BoneBaseScales;
    }

    return pRet;
}
}   // namespace ns_TESRace_GetBoneBaseScales

// @f4 0x140602950  shared/tesforms/character/TESRace.cpp:4185
namespace ns_TESRace_GetWeight {
// One 12-byte slot.  src: reasoned name
struct NiPoint3 {
    char unknown000[0xc];
};

// src: reasoned name
struct TESRace {
    char unknown000[0x188];
    NiPoint3 slots[2];

    NiPoint3* TESRace_GetWeight(int index);
};

NiPoint3* TESNPC_QDefaultMorphWeight(TESRace* object, int index);

// One of the two built-in slots, or the general lookup for other indexes.
NiPoint3* TESRace::TESRace_GetWeight(int aeSex)
{
    if ((uint32_t)aeSex <= SEX_FEMALE)
        return &slots[aeSex];
    return TESNPC_QDefaultMorphWeight(this, aeSex);
}
}   // namespace ns_TESRace_GetWeight

// @f4 0x140602970  shared/tesforms/character/TESRace.cpp:1873
namespace ns_TESRace_GetBodyPartData {
extern "C" {
    extern void* BGSBodyPartData_pDefaultBodyPartData;
}

struct TESRace {
    uint8_t unk000[0x378];
    void* pBodyPartData;
};

extern "C" void* TESRace_GetBodyPartData(const TESRace* self)
{
    void* p = self->pBodyPartData;
    void* fallback = BGSBodyPartData_pDefaultBodyPartData;

    if (p != nullptr)
    {
        fallback = p;
    }

    return fallback;
}
}   // namespace ns_TESRace_GetBodyPartData

// @f4 0x140602990  shared/tesforms/character/TESRace.cpp:1880
namespace ns_TESRace_SetBodyPartData {
class BGSBodyPartData;
// An object with a pointer-sized member at offset 0x378.
struct TESRace {
    uint8_t unk000[0x378];
    void* unk378;

    void TESRace_SetBodyPartData(BGSBodyPartData* value);
};

// Stores the given pointer in the member at 0x378.
void TESRace::TESRace_SetBodyPartData(BGSBodyPartData* apData)
{
    unk378 = apData;
}
}   // namespace ns_TESRace_SetBodyPartData

// @f4 0x1406029a0  shared/tesforms/character/TESRace.cpp:3839
namespace ns_TESRace_GetSoundTagComponent {
struct TESRace { char m_pad[1]; };
TESRace* TESRace_GetSoundTagComponent(TESRace* self) { return (TESRace*)(self + 0x380); }
}   // namespace ns_TESRace_GetSoundTagComponent

// @f4 0x1406029b0  shared/tesforms/character/TESRace.cpp:3847
namespace ns_TESRace_GetSoundForTag {
struct TESRace;

struct TESRace
{
    uint8_t pad0[0x380];
    unsigned char m8; // +0x8
    void GetSoundForTag();
};

void BGSSoundTagComponent_LookupTag(void*);

void TESRace::GetSoundForTag()
{
    BGSSoundTagComponent_LookupTag(&m8);
}
}   // namespace ns_TESRace_GetSoundForTag

// @f4 0x1406029d0  shared/tesforms/character/TESRace.cpp:2096
namespace ns_TESRace_GetMovementTypeDataForMovementType {
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arRhs);
    const char* pData;
};

namespace Movement {
struct MaxSpeeds { float fSpeeds[28]; };
struct TypeData
{
    BSFixedString sTypeName;
    MaxSpeeds kSpeeds;
    float fRotateWhileMoving;
    float fFloatHeight;
};
}

class BGSMovementType
{
public:
    char pad0[0x20];
    BSFixedString sTypeName;
    char pad28[0x98 - 0x28];
    float fRotateWhileMoving;
    float fFloatHeight;
};

class TESRace
{
public:
    bool GetMovementTypeDataForMovementType(const BGSMovementType* apMoveType, Movement::TypeData& arRetTypeData) const;
    bool GetMaxSpeedsForMovementType(const BGSMovementType* apMoveType, Movement::MaxSpeeds& arRetSpeeds) const;
};

// src: PC_PDB_2019 0x1406029d0
bool TESRace::GetMovementTypeDataForMovementType(const BGSMovementType* apMoveType, Movement::TypeData& arRetTypeData) const
{
    bool bResult = apMoveType != 0;
    if (bResult)
    {
        arRetTypeData.sTypeName = apMoveType->sTypeName;
        arRetTypeData.fRotateWhileMoving = apMoveType->fRotateWhileMoving;
        arRetTypeData.fFloatHeight = apMoveType->fFloatHeight;
        bResult = GetMaxSpeedsForMovementType(apMoveType, arRetTypeData.kSpeeds);
    }
    return bResult;
}
}   // namespace ns_TESRace_GetMovementTypeDataForMovementType

// @f4 0x140602a40  shared/tesforms/character/TESRace.cpp:2118
namespace ns_TESRace_GetMaxSpeedsForMovementType {
namespace Movement {
struct MaxSpeeds {
    float speed[7][4];

    MaxSpeeds& operator=(const MaxSpeeds& other) {
        for (unsigned direction = 0; direction < 7; ++direction)
            for (unsigned gait = 0; gait < 4; ++gait)
                speed[direction][gait] = other.speed[direction][gait];
        return *this;
    }
};
}

class BGSMovementType {
public:
    uint8_t formFields[0x28];
    Movement::MaxSpeeds defaultMaxSpeeds;
};

class TESRace {
    bool GetMovementTypeSpeedOverrides(const BGSMovementType* type, Movement::MaxSpeeds& speeds) const;
public:
    bool GetMaxSpeedsForMovementType(const BGSMovementType* type, Movement::MaxSpeeds& speeds) const;
};

// src: PC_PDB_2019 0x140602a40
bool TESRace::GetMaxSpeedsForMovementType(const BGSMovementType* apMoveType, Movement::MaxSpeeds& arRetMaxSpeeds) const {
    const bool found = apMoveType != nullptr;
    if (found && !GetMovementTypeSpeedOverrides(apMoveType, arRetMaxSpeeds))
        arRetMaxSpeeds = apMoveType->defaultMaxSpeeds;
    return found;
}
}   // namespace ns_TESRace_GetMaxSpeedsForMovementType

// @f4 0x140602ac0  shared/tesforms/character/TESRace.cpp:2198
namespace ns_TESRace_GetBaseMovementType {
void* BGSMovementType_GetDefaultMovementType(int32_t index); // creates the entry

// Reasoned: the cached entry i (table at 0x678), created on demand.
struct TESRace
{
    void* TESRace_GetBaseMovementType(int32_t index);

    uint8_t unk000[0x678];
    void*   entries[1]; // 0x678
};

void* TESRace::TESRace_GetBaseMovementType(int32_t aeMoveType)
{
    void* entry = entries[aeMoveType];
    if (entry)
        return entry;
    return BGSMovementType_GetDefaultMovementType(aeMoveType);
}
}   // namespace ns_TESRace_GetBaseMovementType

// @f4 0x140602ae0  shared/tesforms/character/TESRace.cpp:389
namespace ns_TESRace_SetDefaultVoiceType {
class BGSVoiceType;
class TESRace;
extern "C" void* BGSVoiceType_QDefaultVoiceType(uint32_t id);

extern "C" void TESRace_SetDefaultVoiceType(TESRace* self, int32_t aeSex, BGSVoiceType* apVoiceType)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    if (apVoiceType == nullptr) {
        void* result = BGSVoiceType_QDefaultVoiceType(static_cast<uint32_t>(aeSex));
        *reinterpret_cast<void**>(base + 0x368 + static_cast<int64_t>(aeSex) * 8) = result;
    } else {
        *reinterpret_cast<void**>(base + 0x368 + static_cast<int64_t>(aeSex) * 8) = apVoiceType;
    }
}
}   // namespace ns_TESRace_SetDefaultVoiceType

// @f4 0x140602bf0  shared/tesforms/character/TESRace.cpp:2761
namespace ns_TESRace_GetDefaultHeadPart {

struct EntryArray
{
    BGSHeadPart** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    bool Get(uint32_t index, BGSHeadPart*& entry) const
    {
        if (index >= count)
            return false;
        entry = entries[index];
        return true;
    }
};

struct FaceRelatedData
{
    std::aligned_storage<0x30, 8>::type groupState;
    EntryArray* array;
};

struct TESRace
{
    std::aligned_storage<0x698, 8>::type collectionState;
    FaceRelatedData* groups[1];

    BGSHeadPart* TESRace_GetDefaultHeadPart(int32_t groupIndex, uint32_t identifier) const;
};

BGSHeadPart* TESRace::TESRace_GetDefaultHeadPart(int32_t aeSex, uint32_t aeType) const
{
    BGSHeadPart* found = 0;
    FaceRelatedData* group = groups[aeSex];
    if (group && group->array)
    {
        EntryArray* array = group->array;
        BGSHeadPart* entry;
        uint32_t index = 0;
        while (!found && array->Get(index, entry))
        {
            if (entry->eType == aeType)
                found = entry;
            ++index;
        }
    }
    return found;
}
}   // namespace ns_TESRace_GetDefaultHeadPart

// @f4 0x140602c50  shared/tesforms/character/TESRace.cpp:2778
namespace ns_TESRace_AddDefaultHeadPart {
bool IsSelectedValue(int32_t value);

struct BGSHeadPart {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk58;
    uint64_t pSwapForm;
    uint64_t unk68;
    uint32_t unk70;
    int32_t eType;
};

struct SlottedList : BSTArrayHeapAllocator, BSTArrayBase {
};

struct SlotGroup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    SlottedList* items;
};

struct SlotOwner;
inline SlotGroup* GetGroup(SlotOwner* owner, int32_t slot) {
    return reinterpret_cast<SlotGroup**>(reinterpret_cast<char*>(owner) + 0x698)[slot];
}

void TESRace_RemoveDefaultHeadPart(SlotOwner* owner, int32_t slot, BGSHeadPart* item);
bool TESRace_AddDefaultHeadPartSimple(SlotOwner* owner, int32_t slot, BGSHeadPart* item);

// Clears slot first when item's type is selected and the slot already holds an item of that type, then equips.
bool TESRace_AddDefaultHeadPart(SlotOwner* owner, int32_t aeSex, BGSHeadPart* apHeadPart) {
    if (apHeadPart) {
    if (IsSelectedValue(apHeadPart->eType)) {
        SlotGroup* group = GetGroup(owner, aeSex);
        BGSHeadPart* found = 0;
        int32_t type = apHeadPart->eType;
        if (group && group->items) {
            SlottedList* items = group->items;
            for (uint32_t i = 0; !found && i < items->size; ++i) {
                BGSHeadPart* candidate = static_cast<BGSHeadPart**>(items->data)[i];
                if (candidate->eType == type) {
                    found = candidate;
                }
            }
            if (found) {
                TESRace_RemoveDefaultHeadPart(owner, aeSex, found);
            }
        }
    }
    return TESRace_AddDefaultHeadPartSimple(owner, aeSex, apHeadPart);
    }
    return false;
}
}   // namespace ns_TESRace_AddDefaultHeadPart

// @f4 0x140602eb0  shared/tesforms/character/TESRace.cpp:2824
namespace ns_TESRace_SetDefaultHeadPart {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* Unknown_Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The array part that can change its allocation size.
struct Unknown_ArrayBase : BSTArrayBase {
    bool BSTArrayBase_SetAllocSize(const Unknown_Functor& functor, uint32_t allocSize, uint32_t newAllocSize, uint32_t elemSize);
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class Unknown_Item;

// A BSTArray of pointers on the heap allocator.
struct Unknown_Array : BSTArrayHeapAllocator, Unknown_ArrayBase {
    Unknown_Item** Data() const { return static_cast<Unknown_Item**>(data); }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_SetAllocSize(functor, capacity, count, sizeof(Unknown_Item*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    void AddNull()
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Item*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        Unknown_Item** slot = Data() + index;
        if (slot) {
            *slot = nullptr;
        }
    }

    void Add(Unknown_Item* item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Item*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Item** slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

};

// The 0x68-byte record that holds the array.
struct FaceRelatedData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Unknown_Array* items;
};

FaceRelatedData* TESRace_FaceRelatedData_ctor(void* block);

// The owner of one record per slot.
struct TESRace {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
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
    uint64_t unk110;
    uint64_t unk118;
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
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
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
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    FaceRelatedData* records[1]; // indexed by slot
    void SetDefaultHeadPart(int32_t slot, uint32_t index, Unknown_Item* item);
};

// Stores item at index in the item array of the record for slot, creating the record and the array when missing and
// growing the array when it is too short.
void TESRace::SetDefaultHeadPart(int32_t aeSex, uint32_t auiIndex, Unknown_Item* apHeadPart)
{
    if (apHeadPart) {
        FaceRelatedData*& entry = records[aeSex];
        FaceRelatedData* record = entry;
        if (!record) {
            void* block = Unknown_Allocate(0x68);
            if (block) {
                record = TESRace_FaceRelatedData_ctor(block);
            } else {
                record = nullptr;
            }
            entry = record;
        }
        if (!record->items) {
            Unknown_Array* array = static_cast<Unknown_Array*>(Unknown_Allocate(sizeof(Unknown_Array)));
            if (array) {
                BSTArrayHeapAllocator_ctor(array);
                BSTArrayBase_ctor(array);
            } else {
                array = nullptr;
            }
            record->items = array;
        }
        Unknown_Array* array = record->items;
        uint32_t size = array->size;
        if (size <= auiIndex) {
            record->items->Reserve(auiIndex + 1);
            for (uint32_t i = size + 1; i < auiIndex - 1; ++i) {
                record->items->AddNull();
            }
            record->items->Add(apHeadPart);
        } else {
            array->Data()[auiIndex] = apHeadPart;
        }
    }
}
}   // namespace ns_TESRace_SetDefaultHeadPart

// @f4 0x1406030a0  shared/tesforms/character/TESRace.cpp:3074
namespace ns_TESRace_RemoveDefaultHeadPart {
class BGSHeadPart;
// src: reasoned (a list of pointers: data at 0x00, size at 0x10)
struct PointerList
{
    void BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count); // removes entries
    void BSTArray_BGSHeadPart_BSTArrayHeapAllocator_scalar_deleting_dtor(uint32_t flags);                 // deleting destructor

    void**   data; // 0x00
    uint64_t unk08;
    uint32_t size; // 0x10
};

// src: reasoned
struct FaceRelatedData
{
    uint8_t                unk00[0x30];
    PointerList* list; // 0x30
};

// src: reasoned
struct TESRace
{
    void TESRace_RemoveDefaultHeadPart(int32_t slot, BGSHeadPart* item);

    uint8_t         unk000[0x698];
    FaceRelatedData* slots[1]; // 0x698
};

// Removes the item from the slot's list, deleting the list once it is empty.
void TESRace::TESRace_RemoveDefaultHeadPart(int32_t aeSex, BGSHeadPart* apPart)
{
    FaceRelatedData* s = slots[aeSex];
    if (s && s->list)
    {
        PointerList* list = s->list;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < list->size && index == 0xFFFFFFFF; ++i)
        {
            if (list->data[i] == apPart)
                index = i;
        }
        if (index < 0xFFFFFFFF)
            list->BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Remove(index, 1);
        if (slots[aeSex]->list->size == 0)
        {
            PointerList* empty = slots[aeSex]->list;
            if (empty)
                empty->BSTArray_BGSHeadPart_BSTArrayHeapAllocator_scalar_deleting_dtor(1);
            slots[aeSex]->list = NULL;
        }
    }
}
}   // namespace ns_TESRace_RemoveDefaultHeadPart

// @f4 0x140603140  shared/tesforms/character/TESRace.cpp:3093
namespace ns_TESRace_GetHasDefaultHeadPart {
struct Arr8 {
    void** data;
    uint8_t unk08[8];
    uint32_t size;
};

struct Holder {
    uint8_t unk00[0x30];
    Arr8* arr30;
};

struct TESRace {
    uint8_t unk00[0x698];
    Holder* holders698[1];
};

// src: PC_PDB_2019 0x140603140
bool LocalTarget(TESRace* self, int32_t aeSex, void* apPart) {
    bool found = false;
    Holder* h = self->holders698[aeSex];
    if (h && h->arr30) {
        uint32_t n = h->arr30->size;
        uint32_t res = 0xffffffffu;
        for (uint32_t i = 0; i < n && res == 0xffffffffu; ++i) {
            if (h->arr30->data[i] == apPart) {
                res = i;
            }
        }
        if (res < 0xffffffffu) {
            found = true;
        }
    }
    return found;
}
}   // namespace ns_TESRace_GetHasDefaultHeadPart

// @f4 0x1406031c0  shared/tesforms/character/TESRace.cpp:2863
namespace ns_TESRace_AddAvailableHairColor {
class BGSColorForm;
class MemoryManager;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArrayHeapAllocator_ctor(void* allocator) throw();   // the heap allocator's constructor
void BSTArrayBase_ctor(uint32_t* size) throw();    // the array base's constructor

// A list of item pointers (0x18 bytes).
struct L31C0List {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10

    L31C0List()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base.size);
    }
};

// A holder made per kind (0x68 bytes): its item list at +0x20.
struct FaceRelatedData {
    char unk00[0x20];      // 00
    L31C0List* items;      // 20
    char unk28[0x40];      // 28
};

// The owner of the holders: one per kind at +0x698.
struct TESRace {
    char unk000[0x698];        // 000
    FaceRelatedData* holders[1];   // 698
    void AddAvailableHairColor(int32_t kind, BGSColorForm* item);
};

FaceRelatedData* TESRace_FaceRelatedData_ctor(void* memory);  // constructs a holder

// Allocates from the heap through the manager singleton.
__forceinline void* L31C0Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// src: reasoned name (adds an item to a kind's list; the real name is not known yet).
// Makes the kind's holder and its item list on first use, then appends the item.
void TESRace::AddAvailableHairColor(int32_t aeSex, BGSColorForm* apColor)
{
    if (!apColor) {
        return;
    }
    FaceRelatedData*& slot = holders[aeSex];
    FaceRelatedData* holder = slot;
    if (!holder) {
        void* memory = L31C0Allocate(sizeof(FaceRelatedData));
        holder = memory ? TESRace_FaceRelatedData_ctor(memory) : NULL;
        slot = holder;
    }
    if (!holder->items) {
        void* memory = L31C0Allocate(sizeof(L31C0List));
        holder->items = memory ? new (memory) L31C0List : NULL;
    }
    L31C0List* list = holder->items;
    const uint32_t index = list->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&list->allocator),
                                                       list->allocator.capacity, sizeof(void*));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<void**>(list->allocator.data)[index]) void*(apColor);
    }
}
}   // namespace ns_TESRace_AddAvailableHairColor

// @f4 0x1406032f0  shared/tesforms/character/TESRace.cpp:2849
namespace ns_TESRace_AddPresetNPC {
class TESNPC;
class TESRace;
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x698];
    Object2* m698;
};

struct Object2
{
    uint8_t pad0[0x18];
    Object4* m18;
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object5
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* TESRace_FaceRelatedData_ctor(Object3*);
Object3* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_ctor(void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(Object3*);

void TESRace_AddPresetNPC(TESRace* apThis, int aeSex, TESNPC* apNPC)
{
    StackObj20 tmp;
    if (apNPC != 0)
    {
        Object* sub = (Object*)((uint8_t*)apThis + (__int64)aeSex * 8);
        Object2* value9 = sub->m698;
        if (sub->m698 == 0)
        {
            void* value4 = sub->m698;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                void* value2 = sub->m698;
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                value4 = value2;
            }
            Object3* result2 = (Object3*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x68, 0, 0));
            void* value8;
            if (result2 != 0)
            {
                void* result3 = TESRace_FaceRelatedData_ctor(result2);
                value8 = result3;
            }
            else
            {
                value8 = 0;
            }
            sub->m698 = (Object2*)value8;
            value9 = (Object2*)value8;
        }
        Object* value16 = sub;
        if (value9->m18 == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Object3* result5 = (Object3*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x18, 0, 0));
            Object3* value15;
            if (result5 != 0)
            {
                BSTArrayHeapAllocator_ctor(result5);
                BSTArrayBase_ctor(&result5->m10);
                value15 = result5;
            }
            else
            {
                value15 = 0;
            }
            value9->m18 = (Object4*)value15;
            value16 = (Object*)value15;
        }
        Object4* value17 = value9->m18;
        int value18 = value9->m18->m8;
        void* value19 = &value9->m18->m10;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = value17;
        unsigned int result8 = BSTArrayBase_AddUninitialized(value19, &tmp, value18, 8);
        if (result8 != -1)
        {
            void* sub2 = (void*)((uint8_t*)value17->m0 + (__int64)result8 * 8);
            if (sub2 != 0)
            {
                *(void**)sub2 = apNPC;
            }
        }
    }
}
}   // namespace ns_TESRace_AddPresetNPC

// @f4 0x140603420  shared/tesforms/character/TESRace.cpp:1889
namespace ns_TESRace_SetDefaultHairColor {
// TESRace::SetDefaultHairColor  // src: PDB 1.10.155


struct BGSColorForm;  // src: PDB 1.10.155

struct FaceRelatedData  // src: PDB 1.10.155
{
    char pad00[0x28];
    BGSColorForm* pDefaultHairColor;  // 0x28
    char pad30[0x38];
};
static_assert(sizeof(FaceRelatedData) == 0x68, "FaceRelatedData size");

struct TESRace  // src: PDB 1.10.155
{
    char pad00[0x698];
    FaceRelatedData* pFaceRelatedData[2];  // 0x698
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// TESRace::FaceRelatedData::FaceRelatedData  // src: PDB 1.10.155
extern "C" void* TESRace_FaceRelatedData_ctor(void* aThis);

// MemoryManager::Allocate  // src: PDB 1.10.155
extern "C" void* MemoryManager_Allocate(void* aPool, unsigned int aSize, unsigned int aAlign, bool aZeroed);

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

// TESRace_SetDefaultHairColor  // src: PDB 1.10.155
extern "C" void TESRace_SetDefaultHairColor(TESRace* this_ptr, SEX aeSex, BGSColorForm* apCol)
{
    if (apCol != nullptr)
    {
        if (this_ptr->pFaceRelatedData[aeSex] == nullptr)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            FaceRelatedData* v7 = (FaceRelatedData*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(FaceRelatedData), 0, false);
            if (v7 != nullptr)
                v7 = (FaceRelatedData*)TESRace_FaceRelatedData_ctor(v7);
            this_ptr->pFaceRelatedData[aeSex] = v7;
        }
    }

    FaceRelatedData* faceData = this_ptr->pFaceRelatedData[aeSex];
    if (faceData != nullptr)
        faceData->pDefaultHairColor = apCol;
}
}   // namespace ns_TESRace_SetDefaultHairColor

// @f4 0x1406034d0  shared/tesforms/character/TESRace.cpp:1900
namespace ns_TESRace_SetDefaultFaceDetailsTextureSet {
class BGSTextureSet;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct FaceRelatedData {
    uint8_t unk00[0x10];
    void* target;
};

FaceRelatedData* TESRace_FaceRelatedData_ctor(void* memory);

struct TESRace {
    void TESRace_SetDefaultFaceDetailsTextureSet(int32_t index, BGSTextureSet* target);

    uint8_t unk000[0x698];
    FaceRelatedData* slots[1];
};

// Points slot index at the target, creating the slot on first use.
void TESRace::TESRace_SetDefaultFaceDetailsTextureSet(int32_t aeSex, BGSTextureSet* apSet) {
    if (apSet && !slots[aeSex]) {
        void* memory = GetMemoryManager()->Allocate(0x68, 0, false);
        slots[aeSex] = memory ? TESRace_FaceRelatedData_ctor(memory) : 0;
    }
    FaceRelatedData* slot = slots[aeSex];
    if (slot) {
        slot->target = apSet;
    }
}
}   // namespace ns_TESRace_SetDefaultFaceDetailsTextureSet

// @f4 0x140603780  shared/tesforms/character/TESRace.cpp:2686
namespace ns_TESRace_InitializeRootBehaviorGraphNames {
// A path buffer (0x120 bytes): its storage, the text pointer and the length.
struct P3780Path {
    char storage[0x108];     // 000
    const char* text;        // 108
    uint32_t length;         // 110
    char unk114[0x0C];       // 114

    P3780Path() : text(NULL), length(0) {}

    const char* c_str() const
    {
        return text ? text : "";
    }
};

// A pooled string.
struct BSFixedString {
    void* pData;   // 00
};

// A model slot (0x30 bytes): slot 7 (vtable offset 0x38) gives the model's path.
class BGSBehaviorGraphModel {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual const char* GetModelPath();  // 7

    char unk08[0x28];        // 08
};

// The object whose two model names are rebuilt.
struct TESRace {
    char unk000[0x1D8];          // 000
    uint32_t flags;              // 1D8 (bit 9: one model for both)
    char unk1DC[0x10C];          // 1DC
    BGSBehaviorGraphModel models[2];        // 2E8
    BSFixedString names[2];          // 348
    void InitializeRootBehaviorGraphNames();
};

void FilePathUtilities_SplitPath(const char* path, P3780Path* folder, P3780Path* file);          // splits a path
bool AnimationSystemUtils_GetRootBehaviorFilenameFromProject(const char* folder, const char* file, P3780Path* result);        // builds the name
BSFixedString* BSFixedString_ctor_char(BSFixedString* name, const char* text);                       // makes a pooled string
void BSFixedString_operator_assign_2(BSFixedString* name, const BSFixedString* other);                       // assigns a pooled string
void BSFixedString_dtor(BSFixedString* name);                                               // destroys the string

inline bool P3780Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (rebuilds the model names; the real name is not known yet).
// For each of the two models (the first for both when flag 9 is set): splits its path and stores the name built
// from the parts in the object's names at +0x348.
void TESRace::InitializeRootBehaviorGraphNames()
{
    for (uint32_t i = 0; i < 2; ++i) {
        P3780Path rootgraphname;
        P3780Path rootdir;
        P3780Path filename;
        const int32_t index = P3780Bit(flags, 9) ? 0 : static_cast<int32_t>(i);
        FilePathUtilities_SplitPath(models[index].GetModelPath(), &rootdir, &filename);
        if (AnimationSystemUtils_GetRootBehaviorFilenameFromProject(rootdir.c_str(), filename.c_str(), &rootgraphname)) {
            BSFixedString name;
            BSFixedString_operator_assign_2(&names[i], BSFixedString_ctor_char(&name, rootgraphname.c_str()));
            BSFixedString_dtor(&name);
        }
    }
}
}   // namespace ns_TESRace_InitializeRootBehaviorGraphNames

// @f4 0x1406038c0  shared/tesforms/character/TESRace.cpp:2702
namespace ns_TESRace_StripFacegenTextures {
// Gamebryo scene-graph and facegen types; the shared headers do not carry them yet.

class NiRTTI;
class NiAVObject;
class BSShaderProperty;

// The face objects a facegen node owns.
class BSFaceGenData
{
public:
    uint8_t m_unused[0x128];      // 0x000
    NiAVObject** m_faceObjects;   // 0x128
    uint8_t m_unused130[2];       // 0x130
    uint16_t m_numFaceObjects;    // 0x132
};

// One texture of a facegen texture set.
class BSFaceGenTexture
{
public:
    virtual void vf0();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI();   // vtable slot 2

    uint8_t m_unused08[0x28];      // 0x08
    uint64_t m_flags;              // 0x30
    uint8_t m_unused38[0x20];      // 0x38
    BSShaderProperty* m_property;  // 0x58
};

// The texture set a facegen node carries.
class BSFaceGenTextureSet
{
public:
    uint8_t m_unused[0x138];       // 0x000
    BSFaceGenTexture* m_texture;   // 0x138
};

// The shader property whose textures are released.
class BSShaderProperty
{
public:
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void ComputeCRC32();
    virtual void GetDefault();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void ReleaseTextures();   // vtable slot 10
};

class NiAVObject
{
public:
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual BSFaceGenData* GetFaceGenData();       // vtable slot 4
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSFaceGenTextureSet* GetTextureSet();  // vtable slot 8
};

class TESRace
{
public:
    void StripFacegenTextures(NiAVObject* apObj);
};

// The RTTI record of the texture class the facegen code recognises.
extern "C" const NiRTTI BSLightingShaderProperty_ms_RTTI;

// src: PC_PDB_2019 0x1406038c0
void TESRace::StripFacegenTextures(NiAVObject* apObj)
{
    if (!apObj)
        return;

    BSFaceGenData* pData = apObj->GetFaceGenData();
    BSFaceGenTexture* pTexture = 0;
    if (pData)
    {
        for (uint32_t i = 0; i < pData->m_numFaceObjects; ++i)
            this->StripFacegenTextures(pData->m_faceObjects[i]);
    }
    else if (apObj->GetTextureSet() != 0 &&
             (pTexture = apObj->GetTextureSet()->m_texture) != 0 &&
             pTexture->GetRTTI() == &BSLightingShaderProperty_ms_RTTI &&
             ((pTexture->m_flags & 0x200000) > 0 || (pTexture->m_flags & 0x400) > 0))
    {
        pTexture->m_property->ReleaseTextures();
    }
}
}   // namespace ns_TESRace_StripFacegenTextures

// @f4 0x1406039a0  shared/tesforms/character/TESRace.cpp:3115
namespace ns_TESRace_GetBloodImpactMaterial {
extern "C" void* BGSBodyPartData_pDefaultBodyPartData;
extern "C" void* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(void* self, int32_t id);

struct TESRace {
    uint8_t unk000[0x378];
    void* unk378;
    uint8_t unk380[0x28];
    void* unk3a8;
};

extern "C" void* TESRace_GetBloodImpactMaterial(const TESRace* self, int32_t aeLimb)
{
    void* result = self->unk3a8;
    if (aeLimb != BGSBodyPartDefs::LIMB_NONE) {
        void* candidate = self->unk378;
        void* base = BGSBodyPartData_pDefaultBodyPartData;
        if (candidate != nullptr) {
            base = candidate;
        }
        if (base != nullptr) {
            void* obj = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(base, aeLimb);
            if (obj != nullptr) {
                void* value = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x130);
                if (value != nullptr) {
                    result = value;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_TESRace_GetBloodImpactMaterial

// @f4 0x140603a00  shared/tesforms/character/TESRace.cpp:3136
namespace ns_TESRace_GetDismemberBloodArt {
extern "C" void* BGSBodyPartData_pDefaultBodyPartData;
extern "C" void* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(void* self, uint32_t index);

struct TESRace {
    uint8_t unk00[0x378];
    void* p378;
    uint8_t unk380[0x30];
    void* p3b0;
};

extern "C" void* TESRace_GetDismemberBloodArt(const TESRace* self, uint32_t aeLimb)
{
    void* result = self->p3b0;
    if (aeLimb != BGSBodyPartDefs::LIMB_NONE) {
        void* p = self->p378;
        void* base = BGSBodyPartData_pDefaultBodyPartData;
        if (p != nullptr) {
            base = p;
        }
        if (base != nullptr) {
            void* obj = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(base, aeLimb);
            if (obj != nullptr) {
                void* v = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x128);
                if (v != nullptr) {
                    result = v;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_TESRace_GetDismemberBloodArt

// @f4 0x140603a60  shared/tesforms/character/TESRace.cpp:3157
namespace ns_TESRace_GetMeatCapTextureSet {
struct Entry
{
    char pad00[0x140];
    void* value;            // 0x140
};

struct TESRace
{
    char pad00[0x378];
    void* source;           // 0x378
    char pad380[0x38];
    void* fallback;         // 0x3b8

    void* TESRace_GetMeatCapTextureSet(int index);
};

extern void* BGSBodyPartData_pDefaultBodyPartData;
Entry* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(void* source, int index);

void* TESRace::TESRace_GetMeatCapTextureSet(int aeLimb)
{
    void* result = fallback;
    if (aeLimb != BGSBodyPartDefs::LIMB_NONE)
    {
        void* src = source ? source : BGSBodyPartData_pDefaultBodyPartData;
        if (src)
        {
            Entry* entry = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(src, aeLimb);
            if (entry && entry->value)
                result = entry->value;
        }
    }
    return result;
}
}   // namespace ns_TESRace_GetMeatCapTextureSet

// @f4 0x140603ad0  shared/tesforms/character/TESRace.cpp:3188
namespace ns_TESRace_GetMeatCollarTextureSet {
extern "C" void* BGSBodyPartData_pDefaultBodyPartData;
extern "C" void* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(void* self, int index);

struct TESRace {
    uint8_t unk00[0x378];
    void* unk378;
    uint8_t unk380[0x40];
    void* unk3c0;
};

extern "C" void* TESRace_GetMeatCollarTextureSet(const TESRace* self, int aeLimb)
{
    void* rbx = self->unk3c0;
    if (aeLimb != BGSBodyPartDefs::LIMB_NONE) {
        void* rax = self->unk378;
        void* rcx = BGSBodyPartData_pDefaultBodyPartData;
        if (rax != nullptr) {
            rcx = rax;
        }
        if (rcx != nullptr) {
            void* result = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(rcx, aeLimb);
            if (result != nullptr) {
                void* rax2 = *reinterpret_cast<void**>(static_cast<uint8_t*>(result) + 0x148);
                if (rax2 != nullptr) {
                    rbx = rax2;
                }
            }
        }
    }
    return rbx;
}
}   // namespace ns_TESRace_GetMeatCollarTextureSet

// @f4 0x140603b40  shared/tesforms/character/TESRace.cpp:3235
namespace ns_TESRace_GetOnCrippleExplosion {
// src: RTTI (class key)
class BGSExplosion;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xC0];
    BGSExplosion* onCrippleExplosion;
};

// src: RTTI
class TESRace {
public:
    BGSExplosion* GetOnCrippleExplosion(BGSBodyPart* part);

    uint8_t pad000[0x208];
    BGSExplosion* onCrippleExplosion;
};

// The body part's on cripple explosion when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSExplosion* TESRace::GetOnCrippleExplosion(BGSBodyPart* apBodyPart)
{
    BGSExplosion* result = onCrippleExplosion;
    if (apBodyPart && apBodyPart->onCrippleExplosion) {
        result = apBodyPart->onCrippleExplosion;
    }
    return result;
}
}   // namespace ns_TESRace_GetOnCrippleExplosion

// @f4 0x140603b70  shared/tesforms/character/TESRace.cpp:3252
namespace ns_TESRace_GetOnCrippleGenericDebris {
// src: RTTI (class key)
class BGSDebris;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xB8];
    BGSDebris* onCrippleGenericDebris;
};

// src: RTTI
class TESRace {
public:
    BGSDebris* GetOnCrippleGenericDebris(BGSBodyPart* part);

    uint8_t pad000[0x210];
    BGSDebris* onCrippleGenericDebris;
};

// The body part's on cripple generic debris when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSDebris* TESRace::GetOnCrippleGenericDebris(BGSBodyPart* apBodyPart)
{
    BGSDebris* result = onCrippleGenericDebris;
    if (apBodyPart && apBodyPart->onCrippleGenericDebris) {
        result = apBodyPart->onCrippleGenericDebris;
    }
    return result;
}
}   // namespace ns_TESRace_GetOnCrippleGenericDebris

// @f4 0x140603ba0  shared/tesforms/character/TESRace.cpp:3269
namespace ns_TESRace_GetOnCrippleGenericDebrisCount {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11B];
    uint8_t onCrippleGenericDebrisCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetOnCrippleGenericDebrisCount(BGSBodyPart* part);

    uint8_t pad000[0x224];
    uint8_t onCrippleGenericDebrisCount;
};

// The body part's on cripple generic debris count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetOnCrippleGenericDebrisCount(BGSBodyPart* apBodyPart)
{
    uint8_t result = onCrippleGenericDebrisCount;
    if (apBodyPart) {
        uint8_t partCount = apBodyPart->onCrippleGenericDebrisCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace ns_TESRace_GetOnCrippleGenericDebrisCount

// @f4 0x140603c00  shared/tesforms/character/TESRace.cpp:3303
namespace ns_TESRace_GetOnCrippleImpactDataSet {
// src: RTTI (class key)
class BGSImpactDataSet;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xF8];
    BGSImpactDataSet* onCrippleImpactDataSet;
};

// src: RTTI
class TESRace {
public:
    BGSImpactDataSet* GetOnCrippleImpactDataSet(BGSBodyPart* part);

    uint8_t pad000[0x218];
    BGSImpactDataSet* onCrippleImpactDataSet;
};

// The body part's on cripple impact data set when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSImpactDataSet* TESRace::GetOnCrippleImpactDataSet(BGSBodyPart* apBodyPart)
{
    BGSImpactDataSet* result = onCrippleImpactDataSet;
    if (apBodyPart && apBodyPart->onCrippleImpactDataSet) {
        result = apBodyPart->onCrippleImpactDataSet;
    }
    return result;
}
}   // namespace ns_TESRace_GetOnCrippleImpactDataSet

// @f4 0x140603c30  shared/tesforms/character/TESRace.cpp:3320
namespace ns_TESRace_GetOnCrippleDecalCount {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11E];
    uint8_t onCrippleDecalCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetOnCrippleDecalCount(BGSBodyPart* part);

    uint8_t pad000[0x225];
    uint8_t onCrippleDecalCount;
};

// The body part's on cripple decal count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetOnCrippleDecalCount(BGSBodyPart* apBodyPart)
{
    uint8_t result = onCrippleDecalCount;
    if (apBodyPart) {
        uint8_t partCount = apBodyPart->onCrippleDecalCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace ns_TESRace_GetOnCrippleDecalCount

// @f4 0x140603c60  shared/tesforms/character/TESRace.cpp:3340
namespace ns_TESRace_GetDismemberExplosion {
// src: RTTI (class key)
class BGSExplosion;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xA8];
    BGSExplosion* dismemberExplosion;
};

// src: RTTI
class TESRace {
public:
    BGSExplosion* GetDismemberExplosion(BGSBodyPart* part);

    uint8_t pad000[0x228];
    BGSExplosion* dismemberExplosion;
};

// The body part's dismember explosion when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSExplosion* TESRace::GetDismemberExplosion(BGSBodyPart* apBodyPart)
{
    BGSExplosion* result = dismemberExplosion;
    if (apBodyPart && apBodyPart->dismemberExplosion) {
        result = apBodyPart->dismemberExplosion;
    }
    return result;
}
}   // namespace ns_TESRace_GetDismemberExplosion

// @f4 0x140603c90  shared/tesforms/character/TESRace.cpp:3357
namespace ns_TESRace_GetDismemberGenericDebris {
// src: RTTI (class key)
class BGSDebris;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xA0];
    BGSDebris* dismemberGenericDebris;
};

// src: RTTI
class TESRace {
public:
    BGSDebris* GetDismemberGenericDebris(BGSBodyPart* part);

    uint8_t pad000[0x230];
    BGSDebris* dismemberGenericDebris;
};

// The body part's dismember generic debris when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSDebris* TESRace::GetDismemberGenericDebris(BGSBodyPart* apBodyPart)
{
    BGSDebris* result = dismemberGenericDebris;
    if (apBodyPart && apBodyPart->dismemberGenericDebris) {
        result = apBodyPart->dismemberGenericDebris;
    }
    return result;
}
}   // namespace ns_TESRace_GetDismemberGenericDebris

// @f4 0x140603cc0  shared/tesforms/character/TESRace.cpp:3374
namespace ns_TESRace_GetDismemberGenericDebrisCount {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11A];
    uint8_t dismemberGenericDebrisCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetDismemberGenericDebrisCount(BGSBodyPart* part);

    uint8_t pad000[0x244];
    uint8_t dismemberGenericDebrisCount;
};

// The body part's dismember generic debris count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetDismemberGenericDebrisCount(BGSBodyPart* apBodyPart)
{
    uint8_t result = dismemberGenericDebrisCount;
    if (apBodyPart) {
        uint8_t partCount = apBodyPart->dismemberGenericDebrisCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace ns_TESRace_GetDismemberGenericDebrisCount

// @f4 0x140603d20  shared/tesforms/character/TESRace.cpp:3408
// src: RTTI (class key)

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xE8];
    BGSImpactDataSet* dismemberImpactDataSet;
};

// src: RTTI
class TESRace {
public:
    BGSImpactDataSet* GetDismemberImpactDataSet(BGSBodyPart* part);

    uint8_t pad000[0x238];
    BGSImpactDataSet* dismemberImpactDataSet;
};

// The body part's dismember impact data set when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSImpactDataSet* TESRace::GetDismemberImpactDataSet(BGSBodyPart* part)
{
    BGSImpactDataSet* result = dismemberImpactDataSet;
    if (part && part->dismemberImpactDataSet) {
        result = part->dismemberImpactDataSet;
    }
    return result;
}

// @f4 0x140603d50  shared/tesforms/character/TESRace.cpp:3425
namespace ns_TESRace_GetDismemberDecalCount {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11D];
    uint8_t dismemberDecalCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetDismemberDecalCount(BGSBodyPart* part);

    uint8_t pad000[0x245];
    uint8_t dismemberDecalCount;
};

// The body part's dismember decal count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetDismemberDecalCount(BGSBodyPart* apBodyPart)
{
    uint8_t result = dismemberDecalCount;
    if (apBodyPart) {
        uint8_t partCount = apBodyPart->dismemberDecalCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace ns_TESRace_GetDismemberDecalCount

// @f4 0x140603d80  shared/tesforms/character/TESRace.cpp:3442
namespace ns_TESRace_GetExplosion {
// src: RTTI (class key)
class BGSExplosion;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x90];
    BGSExplosion* explosion;
};

// src: RTTI
class TESRace {
public:
    BGSExplosion* GetExplosion(BGSBodyPart* part);

    uint8_t pad000[0x248];
    BGSExplosion* explosion;
};

// The body part's explosion when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSExplosion* TESRace::GetExplosion(BGSBodyPart* apBodyPart)
{
    BGSExplosion* result = explosion;
    if (apBodyPart && apBodyPart->explosion) {
        result = apBodyPart->explosion;
    }
    return result;
}
}   // namespace ns_TESRace_GetExplosion

// @f4 0x140603db0  shared/tesforms/character/TESRace.cpp:3459
namespace ns_TESRace_GetExplosionGenericDebris {
// src: RTTI (class key)
class BGSDebris;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x88];
    BGSDebris* explosionGenericDebris;
};

// src: RTTI
class TESRace {
public:
    BGSDebris* GetExplosionGenericDebris(BGSBodyPart* part);

    uint8_t pad000[0x250];
    BGSDebris* explosionGenericDebris;
};

// The body part's explosion generic debris when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSDebris* TESRace::GetExplosionGenericDebris(BGSBodyPart* apBodyPart)
{
    BGSDebris* result = explosionGenericDebris;
    if (apBodyPart && apBodyPart->explosionGenericDebris) {
        result = apBodyPart->explosionGenericDebris;
    }
    return result;
}
}   // namespace ns_TESRace_GetExplosionGenericDebris

// @f4 0x140603de0  shared/tesforms/character/TESRace.cpp:3476
namespace ns_TESRace_GetExplosionGenericDebrisCount {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11C];
    uint8_t explosionGenericDebrisCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetExplosionGenericDebrisCount(BGSBodyPart* part);

    uint8_t pad000[0x264];
    uint8_t explosionGenericDebrisCount;
};

// The body part's explosion generic debris count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetExplosionGenericDebrisCount(BGSBodyPart* apBodyPart)
{
    uint8_t result = explosionGenericDebrisCount;
    if (apBodyPart) {
        uint8_t partCount = apBodyPart->explosionGenericDebrisCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace ns_TESRace_GetExplosionGenericDebrisCount

// @f4 0x140603e40  shared/tesforms/character/TESRace.cpp:3510
namespace ns_TESRace_GetExplosionImpactDataSet {
// src: RTTI (class key)
class BGSImpactDataSet;

// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0xF0];
    BGSImpactDataSet* explosionImpactDataSet;
};

// src: RTTI
class TESRace {
public:
    BGSImpactDataSet* GetExplosionImpactDataSet(BGSBodyPart* part);

    uint8_t pad000[0x258];
    BGSImpactDataSet* explosionImpactDataSet;
};

// The body part's explosion impact data set when it has one, else the race's.  src: modding community (Buffout 4 PDB)
BGSImpactDataSet* TESRace::GetExplosionImpactDataSet(BGSBodyPart* apBodyPart)
{
    BGSImpactDataSet* result = explosionImpactDataSet;
    if (apBodyPart && apBodyPart->explosionImpactDataSet) {
        result = apBodyPart->explosionImpactDataSet;
    }
    return result;
}
}   // namespace ns_TESRace_GetExplosionImpactDataSet

// @f4 0x140603e70  shared/tesforms/character/TESRace.cpp:3527
namespace ns_TESRace_GetExplosionDecalCount {
// One body part's data.  src: RTTI
class BGSBodyPart {
public:
    uint8_t pad000[0x11F];
    uint8_t explosionDecalCount;
};

// src: RTTI
class TESRace {
public:
    uint8_t GetExplosionDecalCount(BGSBodyPart* part);

    uint8_t pad000[0x265];
    uint8_t explosionDecalCount;
};

// The body part's explosion decal count when it is set, else the race's.  src: modding community (Buffout 4 PDB)
uint8_t TESRace::GetExplosionDecalCount(BGSBodyPart* apBodyPart)
{
    uint8_t result = explosionDecalCount;
    if (apBodyPart) {
        uint8_t partCount = apBodyPart->explosionDecalCount;
        if (partCount) {
            result = partCount;
        }
    }
    return result;
}
}   // namespace ns_TESRace_GetExplosionDecalCount

// @f4 0x140603ea0  shared/tesforms/character/TESRace.cpp:3543
namespace ns_TESRace_GetSubsegmentExplosion {
// An object with a pointer-sized member at offset 0x268.
class BGSExplosion;
struct TESRace {
    uint8_t unk000[0x268];
    BGSExplosion* Data_pSubsegmentExplosion;

    BGSExplosion* TESRace_GetSubsegmentExplosion();
};

// Returns the member at 0x268.
BGSExplosion* TESRace::TESRace_GetSubsegmentExplosion()
{
    return Data_pSubsegmentExplosion;
}
}   // namespace ns_TESRace_GetSubsegmentExplosion

// @f4 0x140603eb0  shared/tesforms/character/TESRace.cpp:2229
namespace ns_TESRace_AddEquipSlot {
class BGSEquipSlot;

struct EquipSlotData
{
    bool operator==(const BGSEquipSlot* slot) const { return equipSlot == slot; }

    BGSEquipSlot* equipSlot;  // 00
    void* node;               // 08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class K>
    uint32_t Add(K item);

    template <class K>
    uint32_t GetItemIndex(const K& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < this->size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(this->data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    T& operator[](uint32_t index) { return this->data[index]; }
    uint32_t GetSize() const { return this->size; }
};

class TESRace
{
public:
    void AddEquipSlot(BGSEquipSlot* slot);

    char pad000[0x5D8];
    BSTArray<EquipSlotData, BSTArrayHeapAllocator> equipSlots;  // 5D8
};

// src: PC_PDB_2019 0x140603eb0
void TESRace::AddEquipSlot(BGSEquipSlot* apEquipSlot)
{
    if (equipSlots.GetItemIndex(apEquipSlot) == (uint32_t)-1 && equipSlots.GetSize() + 1 < 16) {
        equipSlots.Add(apEquipSlot);
    }
}
}   // namespace ns_TESRace_AddEquipSlot

// @f4 0x140603f90  shared/tesforms/character/TESRace.cpp:2280
namespace ns_TESRace_QCanUseWeaponType {
struct TESRace {
    uint8_t unk00[0x5f0];
    int uiValidEquipTypes;
    bool QCanUseWeaponType(int bit) const;
};

bool TESRace::QCanUseWeaponType(int aeType) const
{
    return (uiValidEquipTypes & (1 << aeType)) != 0;
}
}   // namespace ns_TESRace_QCanUseWeaponType

// @f4 0x140603fb0  shared/tesforms/character/TESRace.cpp:2287
namespace ns_TESRace_QCanUseWeapons {
// The object holding the flag word tested here.  src: reasoned name
struct TESRace {
    char pad00[0x5f0];
    uint32_t uiValidEquipTypes;     // +0x5f0
    bool QCanUseWeapons();
};

// Tells whether any of the low selection bits is set.  src: reasoned name
bool TESRace::QCanUseWeapons()
{
    return (uiValidEquipTypes & 0x1fe) > 0;
}
}   // namespace ns_TESRace_QCanUseWeapons

// @f4 0x140603fd0  shared/tesforms/character/TESRace.cpp:2295
namespace ns_TESRace_QCanUseMeleeWeapons {
// src: RTTI
class TESRace {
public:
    bool QCanUseMeleeWeapons();

    uint8_t pad00[0x5F0];
    uint8_t flags;
};

// Whether flag 0x7E is set.  src: modding community (Buffout 4 PDB)
bool TESRace::QCanUseMeleeWeapons()
{
    return (flags & 0x7E) > 0;
}
}   // namespace ns_TESRace_QCanUseMeleeWeapons

// @f4 0x140603ff0  shared/tesforms/character/TESRace.cpp:2304
namespace ns_TESRace_SetCanUseEquipType {
class TESRace;
extern "C" void TESRace_SetCanUseEquipType(TESRace* rcx, uint32_t auiEquipType, bool abValue)
{
    struct TargetStruct {
        uint8_t unk00[0x5f0];
        uint32_t value;
    };

    TargetStruct* target = (TargetStruct*)rcx;
    uint32_t mask = 1 << auiEquipType;

    if (abValue != 0)
    {
        target->value |= mask;
    }
    else
    {
        target->value &= ~mask;
    }
}
}   // namespace ns_TESRace_SetCanUseEquipType

// @f4 0x140604020  shared/tesforms/character/TESRace.cpp:2315
namespace ns_TESRace_QCanUseEquipType {
struct TESRace {
    uint8_t unk00[0x5f0];
    int uiValidEquipTypes;
    bool QCanUseEquipType(unsigned int bit) const;
};

bool TESRace::QCanUseEquipType(unsigned int auiEquipType) const
{
    return (uiValidEquipTypes & (1 << auiEquipType)) != 0;
}
}   // namespace ns_TESRace_QCanUseEquipType

// @f4 0x140604140  shared/tesforms/character/TESRace.cpp:2746
namespace ns_TESRace_GetTintingTemplateEntryByID {
// The result of a ForEach functor: kContinue keeps iterating, kStop ends the pass.
namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BGSCharacterTint {
    namespace Template {
        class Entry;       // an entry of the tint template (has Name, ChargenConditions, eSlot, usUniqueID)
        class Group;       // the entries of one slot group
        class Groups;      // the template itself: the BSTArray<Group*> with AddGroup / GetFirstEntryForSlot
    }
}

// The two nested lambdas of GetTintingTemplateEntryByID, by what they capture (their closure types have no name):
// the inner one looks an entry up by ID and remembers it, the outer one runs it over a group and reports eResult.
struct FindEntryByIDFunctor {
    unsigned short* pusID;                           // the ID looked for
    BGSCharacterTint::Template::Entry** ppEntry;      // the entry found (null while not found)
};
struct ForEachGroupFunctor {
    BSContainer::ForEachResult* peResult;
    FindEntryByIDFunctor* pFindEntry;
};

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>::ForEach<lambda> (the functor is taken by reference)
BSContainer::ForEachResult BSTArray_ForEach_lambda_d338042d(BGSCharacterTint::Template::Groups* apGroups, ForEachGroupFunctor& arFunctor);

// src: PC_PDB_2019 (class layout); TESForm at 0, then nine more bases up to 0xC0 (TESFullName, TESDescription,
// TESSpellList, BGSSkinForm, BGSBipedObjectForm, BGSKeywordForm, BGSAttackDataForm, BGSPropertySheet,
// BGSPreloadable) and the race's own data. Members whose type is not in include/ yet keep their size under their
// own name.
class TESRace : public TESForm
{
public:
    struct FaceRelatedData;

    BGSCharacterTint::Template::Entry* GetTintingTemplateEntryByID(unsigned short ausID) const;

private:
    unsigned char tesFullName[16];                                       // 0x020  TESFullName (base)
    unsigned char tesDescription[24];                                    // 0x030  TESDescription (base)
    unsigned char tesspellList[16];                                      // 0x048  TESSpellList (base)
    unsigned char bgsSkinForm[16];                                       // 0x058  BGSSkinForm (base)
    unsigned char bgsBipedObjectForm[16];                                // 0x068  BGSBipedObjectForm (base)
    unsigned char bgsKeywordForm[32];                                    // 0x078  BGSKeywordForm (base)
    unsigned char bgsAttackDataForm[16];                                 // 0x098  BGSAttackDataForm (base)
    unsigned char bgsPropertySheet[16];                                  // 0x0A8  BGSPropertySheet (base)
    unsigned char bgsPreloadable[8];                                     // 0x0B8  BGSPreloadable (base)
    unsigned char pSkeletonModel[96];                                    // 0x0C0  TESModel
    unsigned char pSkeletonChargenModel[96];                             // 0x120  TESModel
    unsigned char Data[256];                                             // 0x180  RACE_DATA
    float fClampFaceGeoValue;                                            // 0x280
    float fClampFaceGeoValue2;                                           // 0x284
    unsigned char pBodyTextureModels[96];                                // 0x288  BGSTextureModel
    unsigned char pBehaviorGraph[96];                                    // 0x2E8  BGSBehaviorGraphModel
    BSFixedString pRootBehaviorGraphName[2];                             // 0x348
    BSFixedString pBehaviorGraphProjectName[2];                          // 0x358
    class BGSVoiceType* pDefaultVoiceType[2];                            // 0x368
    class BGSBodyPartData* pBodyPartData;                                // 0x378
    void* SoundTagComponent;                                             // 0x380  BGSSoundTagComponent
    unsigned char AttachParents[24];                                     // 0x388  BGSAttachParentArray
    BSFixedString cFormEditorID;                                         // 0x3A0
    class BGSMaterialType* pBloodImpactMaterial;                         // 0x3A8
    class BGSArtObject* pDismemberBlood;                                 // 0x3B0
    class BGSTextureSet* pMeatCapTextureSet;                             // 0x3B8
    class BGSTextureSet* pMeatCollarTextureSet;                          // 0x3C0
    class BGSSoundDescriptorForm* pCorpseOpenSound;                      // 0x3C8
    class BGSSoundDescriptorForm* pCorpseCloseSound;                     // 0x3D0
    BSFixedString cBipedObjectNameA[32];                                 // 0x3D8
    class ActorValueInfo* pBipedObjectConditionA[32];                    // 0x4D8
    unsigned char EquipSlotArray[24];                                    // 0x5D8  BSTArray<EquipSlotData, BSTArrayHeapAllocator>
    unsigned int uiValidEquipTypes;                                      // 0x5F0
    class TESObjectWEAP* pUnarmedWeapon;                                 // 0x5F8
    TESRace* pMorphRace;                                                 // 0x600
    TESRace* pArmorParentRace;                                           // 0x608
    class TESQuest* pDialogueQuest;                                      // 0x610
    unsigned char SpeedOverrideA[24];                                    // 0x618  BSTArray<MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>
    unsigned char pPhonemeTargetsA[24];                                  // 0x630  BSTArray<BSFixedString, BSTArrayHeapAllocator>
    unsigned char MorphSliders[48];                                      // 0x648  BSTHashMap<unsigned int, BGSCharacterMorph::Slider*, BSTDefaultScatterTable>
    class BGSMovementType* pBaseMoveTypesA[4];                           // 0x678
    FaceRelatedData* pFaceRelatedData[2];                                // 0x698  male, female
    struct BodyMorphData* pBodyMorphData[2];                             // 0x6A8
    unsigned char HairColorLookupTexture[16];                            // 0x6B8  TESTexture
    unsigned char HairColorLookupTextureExt[16];                         // 0x6C8  TESTexture
};

// The per-sex face data of a race; its tint template (reasoned name) is what this function searches.
struct TESRace::FaceRelatedData {
    BGSCharacterTint::Template::Groups* pTintingTemplate;                // 0x00
};

// src: PC_PDB_2019 0x140604140
BGSCharacterTint::Template::Entry* TESRace::GetTintingTemplateEntryByID(unsigned short ausID) const
{
    BGSCharacterTint::Template::Entry* pret = 0;
    BSContainer::ForEachResult eResult;
    // Q14: a signed counter with an unsigned bound: the loop then walks the array by pointer and keeps the 32-bit test
    for (int i = 0; !pret && i < 2u; ++i) {
        FindEntryByIDFunctor kFindEntry = { &ausID, &pret };
        ForEachGroupFunctor kForEachGroup = { &eResult, &kFindEntry };
        BSContainer::ForEachResult eGroupResult = BSContainer::kContinue;
        FaceRelatedData* pData = pFaceRelatedData[i];
        if (pData && pData->pTintingTemplate)
            eGroupResult = BSTArray_ForEach_lambda_d338042d(pData->pTintingTemplate, kForEachGroup);
        eResult = eGroupResult;
    }
    return pret;
}
}   // namespace ns_TESRace_GetTintingTemplateEntryByID

// @f4 0x1406041e0  shared/tesforms/character/TESRace.cpp:3792
namespace ns_TESRace_GetApplicableMorphSliders {
struct Object
{
    void* dispatch;
    void* parent;
    uint64_t flags;
    void* name;
    ObjectData data;
};

struct ObjectList
{
    Object** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    Object** At(uint32_t index) const
    {
        if (!count)
            return 0;
        return entries + index;
    }
};

struct FaceRelatedData
{
    uint8_t groupState[0x38];
    ObjectList* objects;
};

struct TESRace
{
    uint8_t collectionState[0x698];
    FaceRelatedData* groups[1];
};

struct SelectionBuffer
{
    void* allocator;
    uint32_t* allocation;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(SelectionBuffer* output);
void BSTArray_AppendTo_uint(ObjectData* objectData, SelectionBuffer* output);

void TESRace_GetApplicableMorphSliders(const TESRace* collection, int32_t aeSex, SelectionBuffer* arArrayToFill)
{
    if (arArrayToFill->allocation)
    {
        BSScrapArrayAllocator_Deallocate(arArrayToFill);
        arArrayToFill->count = 0;
    }

    FaceRelatedData* group = collection->groups[aeSex];
    if (group && group->objects)
    {
        ObjectList* objects = group->objects;
        Object** current = objects->At(0);
        Object** end = objects->At(objects->count);
        for (; current != end; ++current)
        {
            Object* object = *current;
            BSTArray_AppendTo_uint(&object->data, arArrayToFill);
        }
    }
}
}   // namespace ns_TESRace_GetApplicableMorphSliders

// @f4 0x1406043a0  shared/tesforms/character/TESRace.cpp:3693
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESRace_RemoveMorphGroup {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BGSCharacterMorph
{
struct Group;
}

template <class T, class A>
unsigned int FindArrayItem(const BSTArray<T, A>& arArray, const T& arItem)
{
    unsigned int uiIndex = (unsigned int)-1;
    for (unsigned int i = 0; i < arArray.size && uiIndex == (unsigned int)-1; ++i)
    {
        if (((const T*)arArray.QBuffer())[i] == arItem)
            uiIndex = i;
    }
    return uiIndex;
}

template <class T, class A>
void RemoveArrayItem(BSTArray<T, A>& arArray, unsigned int auiIndex)
{
    if (arArray.size == 1)
    {
        if (arArray.QBuffer())
            arArray.size = 0;
    }
    else
    {
        arArray.MoveItems(arArray.QBuffer(), auiIndex, auiIndex + 1, arArray.size - auiIndex - 1, sizeof(T));
        --arArray.size;
    }
}

class TESRace
{
public:
    // Face data for one sex.
    struct FaceRelatedData
    {
        char m_pad0[0x38];
        BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>* pMorphGroups;  // 0x38
    };

    void RemoveMorphGroup(BGSCharacterMorph::Group& arGroup);

    char m_pad0[0x698];
    FaceRelatedData* pFaceRelatedData[2];  // 0x698
};

// src: PC_PDB_2019 0x1406043a0
void TESRace::RemoveMorphGroup(BGSCharacterMorph::Group& arGroup)
{
    bool bRemoved = false;
    for (unsigned int i = 0; !bRemoved && i < 2; ++i)
    {
        FaceRelatedData* pData = pFaceRelatedData[i];
        if (pData && pData->pMorphGroups)
        {
            BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>* pMorphGroups = pData->pMorphGroups;
            BGSCharacterMorph::Group* pGroup = &arGroup;
            unsigned int uiIndex = FindArrayItem(*pMorphGroups, pGroup);
            if (uiIndex < (unsigned int)-1)
            {
                bRemoved = true;
                RemoveArrayItem(*pData->pMorphGroups, uiIndex);
            }
        }
    }
}
}   // namespace ns_TESRace_RemoveMorphGroup
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140604490  shared/tesforms/character/TESRace.cpp:3613
namespace ns_TESRace_GetMorphSlider {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x650];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, uint32_t auiID)
{
    void* value = 0;
    Entry* e = table->table.find(auiID);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_TESRace_GetMorphSlider

// @f4 0x1406047a0  shared/tesforms/character/TESRace.cpp:4207
namespace ns_TESRace_CreateFacialBoneRegion {
// src: PC_PDB_2019 0x1406047a0 (declaration types; members are read and written at byte offsets)

extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);
uint8_t* TESRace_FaceRelatedData_ctor(uint8_t*);
uint8_t* BGSCharacterMorph_FacialBoneRegion_ctor(uint8_t*, uint32_t);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
uint8_t* BSTArrayBase_ctor(uint8_t*);
uint8_t* BSTArrayHeapAllocator_ctor(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* TESRace_CreateFacialBoneRegion(uint8_t* self, int32_t aeSex, uint32_t auiID)
{
    uint64_t l18[2];
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint64_t t0;
    uint8_t* allocate;
    uint8_t* r2;
    uint8_t* allocate2;
    uint64_t t4;
    uint8_t* allocate3;
    uint8_t* r6;
    uint64_t t7;
    uint64_t t8;
    uint32_t t9;
    uint32_t addUninitialized;
    t0 = *(uint64_t*)((self + (int64_t)aeSex * 8) + 0x698);
    if ((t0 == (uint64_t)0)) {
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        allocate = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)0x68, 0, false);
        if (((uint64_t)allocate != (uint64_t)0)) {
            r2 = TESRace_FaceRelatedData_ctor(allocate);
            v0 = r2;
        } else {
            v0 = 0;
        }
        *(uint64_t*)((self + (int64_t)aeSex * 8) + 0x698) = (uint64_t)v0;
        v1 = v0;
    } else {
        v1 = (uint8_t*)t0;
    }
    if ((*(uint64_t*)(v1 + 0x40) == (uint64_t)0)) {
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        allocate2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)0x18, 0, false);
        if (((uint64_t)allocate2 != (uint64_t)0)) {
            BSTArrayHeapAllocator_ctor(allocate2);
            BSTArrayBase_ctor((allocate2 + 0x10));
            v2 = allocate2;
        } else {
            v2 = 0;
        }
        t4 = *(uint64_t*)((self + (int64_t)aeSex * 8) + 0x698);
        *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x40) = (uint64_t)v2;
        v3 = (uint8_t*)t4;
    } else {
        v3 = v1;
    }
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    allocate3 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)0x90, 0, false);
    if (((uint64_t)allocate3 != (uint64_t)0)) {
        r6 = BGSCharacterMorph_FacialBoneRegion_ctor(allocate3, auiID);
        v4 = r6;
        v5 = r6;
    } else {
        v4 = 0;
        v5 = 0;
    }
    t7 = *(uint64_t*)((self + (int64_t)aeSex * 8) + 0x698);
    t8 = *(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x40);
    t9 = *(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x8);
    *(uint64_t*)(l18) = (uint64_t)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    *(uint64_t*)((uint8_t*)l18 + 0x8) = t8;
    addUninitialized = BSTArrayBase_AddUninitialized((uint8_t*)(t8 + (uint64_t)0x10), ((uint8_t*)l18), t9, 8);
    if ((addUninitialized != 0xffffffffu)) {
        if (((*(uint64_t*)((uint8_t*)(uint8_t*)t8) + ((uint64_t)addUninitialized * (uint64_t)8)) != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t8) + ((uint64_t)addUninitialized * (uint64_t)8))) = (uint64_t)v5;
        }
    }
    return v5;
}
}   // namespace ns_TESRace_CreateFacialBoneRegion

// @f4 0x140604930  shared/tesforms/character/TESRace.cpp:4221
namespace ns_TESRace_GetFacialBoneRegion_uint {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};


// src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion; its ID at 0x88, from the offsets this function reads)
class BGSCharacterMorph
{
public:
    class FacialBoneRegion
    {
    public:
        char cData[0x88];
        unsigned int uiID;
    };
};

// src: PC_PDB_2019 (TESRace, 1752 bytes: pFaceRelatedData[2] at 0x698)
class TESRace
{
public:
    // A race's face data for one sex (its facial bone regions at 0x40).
    struct FaceRelatedData
    {
        char cData[0x40];
        BSTArray<BGSCharacterMorph::FacialBoneRegion*>* pFacialBoneRegions;
    };

    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiID) const;
    FaceRelatedData* GetFaceRelatedData(SEX aeSex) const { return pFaceRelatedData[aeSex]; }

    char cTESRace[0x698];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

// The lambda in TESRace.cpp: keeps the region with the ID.
class FindFacialBoneRegionFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSCharacterMorph::FacialBoneRegion* apRegion) const
    {
        if (apRegion->uiID == ruiID)
            rpRegion = apRegion;
        return rpRegion ? BSContainer::Stop : BSContainer::Continue;
    }

    const unsigned int& ruiID;
    BGSCharacterMorph::FacialBoneRegion*& rpRegion;
};

// The facial bone region with the ID, from either sex's face data.
// src: PC_PDB_2019 0x140604930
BGSCharacterMorph::FacialBoneRegion* TESRace::GetFacialBoneRegion(unsigned int auiID) const
{
    BGSCharacterMorph::FacialBoneRegion* pRegion = 0;
    for (unsigned int uiSex = 0; !pRegion && uiSex < SEX_COUNT; ++uiSex)
    {
        FaceRelatedData* pData = GetFaceRelatedData(static_cast<SEX>(uiSex));
        if (pData && pData->pFacialBoneRegions)
        {
            const FindFacialBoneRegionFunctor func = { auiID, pRegion };
            pData->pFacialBoneRegions->ForEach(func);
        }
    }
    return pRegion;
}
}   // namespace ns_TESRace_GetFacialBoneRegion_uint

// @f4 0x1406049c0  shared/tesforms/character/TESRace.cpp:4235
namespace ns_TESRace_GetFacialBoneRegionSex {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};


// A facial bone region of a race (its ID at 0x88).  src: layout from the offsets this function reads
class BGSFacialBoneRegion
{
public:
    char cData[0x88];
    unsigned int uiID;
};

// src: PC_PDB_2019 (TESRace, 1752 bytes: pFaceRelatedData[2] at 0x698)
class TESRace
{
public:
    // A race's face data for one sex (its facial bone regions at 0x40).
    struct FaceRelatedData
    {
        char cData[0x40];
        BSTArray<BGSFacialBoneRegion*>* pFacialBoneRegions;
    };

    SEX GetFacialBoneRegionSex(unsigned int auiID) const;
    FaceRelatedData* GetFaceRelatedData(SEX aeSex) const { return pFaceRelatedData[aeSex]; }

    char cTESRace[0x698];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

// The lambda in TESRace.cpp: notes the sex whose face data has the region.
class FindFacialBoneRegionFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSFacialBoneRegion* apRegion) const
    {
        if (apRegion->uiID == ruiID)
            reSex = static_cast<SEX>(ruiSex);
        return reSex == SEX_COUNT ? BSContainer::Continue : BSContainer::Stop;
    }

    const unsigned int& ruiID;
    SEX& reSex;
    const unsigned int& ruiSex;
};

// The sex whose face data has the facial bone region with the ID (SEX_COUNT if none).
// src: PC_PDB_2019 0x1406049c0
SEX TESRace::GetFacialBoneRegionSex(unsigned int auiID) const
{
    SEX eSex = SEX_COUNT;
    for (unsigned int uiSex = 0; eSex == SEX_COUNT && uiSex < SEX_COUNT; ++uiSex)
    {
        FaceRelatedData* pData = GetFaceRelatedData(static_cast<SEX>(uiSex));
        if (pData && pData->pFacialBoneRegions)
        {
            const FindFacialBoneRegionFunctor func = { auiID, eSex, uiSex };
            pData->pFacialBoneRegions->ForEach(func);
        }
    }
    return eSex;
}
}   // namespace ns_TESRace_GetFacialBoneRegionSex

// @f4 0x140604a50  shared/tesforms/character/TESRace.cpp:4255
namespace ns_TESRace_GetFacialBoneRegionByIndex {
uint64_t TESRace_GetFacialBoneRegionByIndex(uint64_t self, uint64_t aeSex, uint64_t auiIndex)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(aeSex)))) * 8) + 0x698);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x40);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x10);
            if (!(static_cast<uint32_t>(auiIndex) >= value3)) {
                const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + (static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) * 8));
                return value5;
            }
            return static_cast<uint64_t>(0);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_TESRace_GetFacialBoneRegionByIndex

// @f4 0x140604a90  shared/tesforms/character/TESRace.cpp:4270
namespace ns_TESRace_GetFacialBoneRegion_SEX {
extern "C" __declspec(dllimport) int _stricmp(const char*, const char*);

namespace detail
{
    template <class T, bool B> class BSFixedString;
}

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& arString);


namespace BGSCharacterMorph
{
    class FacialBoneRegion
    {
    public:
        char pad00[0x28];
        char Name[8];    // 0x28
    };
}

struct RegionIter
{
    BGSCharacterMorph::FacialBoneRegion** p;
    RegionIter(BGSCharacterMorph::FacialBoneRegion** ap) : p(ap) {}
    bool operator!=(const RegionIter& o) const { return p != o.p; }
    RegionIter& operator++() { ++p; return *this; }
    BGSCharacterMorph::FacialBoneRegion* operator*() const { return *p; }
};

struct RegionList
{
    BGSCharacterMorph::FacialBoneRegion** data;    // 0x00
    uint32_t capacity;                             // 0x08
    uint32_t pad0c;
    uint32_t size;                                 // 0x10

    RegionIter begin() const { return RegionIter(size == 0 ? 0 : data); }
    RegionIter end() const { return RegionIter(size == 0 ? 0 : data + size); }
};

struct FaceRelatedData
{
    char pad00[0x40];
    RegionList* pRegions;     // 0x40
};

class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* TESRace_GetFacialBoneRegion_SEX(SEX aeSex, const char* apName) const;

    char pad00[0x698];
    FaceRelatedData* pFaceRelatedData[2];     // 0x698
};

// addr: 0x140604a90
// src: reasoned from PC_PDB_2019 0x140604a90 (TESRace::GetFacialBoneRegion)
BGSCharacterMorph::FacialBoneRegion* TESRace::TESRace_GetFacialBoneRegion_SEX(SEX aeSex, const char* apName) const
{
    FaceRelatedData* face = pFaceRelatedData[aeSex];
    BGSCharacterMorph::FacialBoneRegion* result = 0;
    if (face && face->pRegions)
    {
        const RegionList& list = *face->pRegions;
        for (RegionIter it = list.begin(), last = list.end(); it != last; ++it)
        {
            BGSCharacterMorph::FacialBoneRegion* region = *it;
            if (_stricmp(apName, GetTextAfterLocalizationId(*reinterpret_cast<const detail::BSFixedString<char, true>*>(region->Name))) == 0)
            {
                result = region;
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_TESRace_GetFacialBoneRegion_SEX

// @f4 0x140604cd0  shared/tesforms/character/TESRace.cpp:4312
namespace ns_TESRace_CalcFacialBoneTransform {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

class EffectTarget;
struct EffectEntry {
    uint64_t key;
    EffectTarget* value;
    EffectEntry* next;
};

// A BSTHashMap of 64-bit keys to targets.  src: modding community (BSTHashMap)
struct FacialBoneRegion {
    bool GetAt(const uint64_t& key, EffectTarget*& value) const {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        EffectEntry* found = 0;
        if (entries) {
            EffectEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result) {
            value = found->value;
        }
        return result;
    }

    uint8_t unk00[0x4c];
    uint32_t capacity;
    uint64_t unk50;
    EffectEntry* sentinel;
    uint64_t unk60;
    EffectEntry* entries;
};

struct EffectManager;
FacialBoneRegion* TESRace_GetFacialBoneRegion_uint(EffectManager* manager, uint32_t index);
void BGSCharacterMorph_TransformMinMax_CalcWeightedTransform(EffectTarget* target, void* source, void* data, float strength);

// Applies the effect to the target stored for key in map index; false when there is none.
bool TESRace_CalcFacialBoneTransform(EffectManager* manager, void* arResult, const uint64_t* arcBone, uint32_t auiRegionID, void* arWeights, float aIntensity) {
    FacialBoneRegion* map = TESRace_GetFacialBoneRegion_uint(manager, auiRegionID);
    if (!map) {
        return false;
    }
    EffectTarget* target;
    if (map->GetAt(*arcBone, target) && target) {
        BGSCharacterMorph_TransformMinMax_CalcWeightedTransform(target, arResult, arWeights, aIntensity);
        return true;
    }
    return false;
}
}   // namespace ns_TESRace_CalcFacialBoneTransform

// @f4 0x140604da0  shared/tesforms/character/TESRace.cpp:3713
namespace ns_TESRace_GetOwnerMorphGroupForPreset {
namespace BGSCharacterMorph
{
    struct Group
    {
        BSFixedString Name;   // 0x00
        char PresetsA[0x18];  // 0x08
        char SlidersA[0x18];  // 0x20
        unsigned short usPresetMaskID;  // 0x38
    };
}

// The closure of the lambda the original passes to ForEach: [&auiPresetID, &pret]
struct FindPresetGroup
{
    FindPresetGroup(unsigned int& arPresetID, const BGSCharacterMorph::Group*& arRet) throw()
        : pPresetID(&arPresetID), ppRet(&arRet) {}

    unsigned int* pPresetID;
    const BGSCharacterMorph::Group** ppRet;
};

struct GroupArray
{
    // BSTArray<BGSCharacterMorph::Group*>::ForEach<lambda>; the lambda type cannot be named in a declaration
    void BSTArray_ForEach_lambda_5363602d(FindPresetGroup& arFunctor) const;
};

class TESRace
{
public:
    struct FaceRelatedData
    {
        char pad00[0x38];
        GroupArray* pMorphGroups;  // 0x38
    };

    const BGSCharacterMorph::Group* GetOwnerMorphGroupForPreset(unsigned int auiPresetID) const;

    char pad000[0x698];
    FaceRelatedData* pFaceRelatedData[2];  // 0x698
};

// src: PC_PDB_2019 0x140604da0
const BGSCharacterMorph::Group* TESRace::GetOwnerMorphGroupForPreset(unsigned int auiPresetID) const
{
    const BGSCharacterMorph::Group* pret = 0;
    for (int i = 0; !pret && i < 2u; ++i)
    {
        FindPresetGroup fn(auiPresetID, pret);
        if (pFaceRelatedData[i] && pFaceRelatedData[i]->pMorphGroups)
            pFaceRelatedData[i]->pMorphGroups->BSTArray_ForEach_lambda_5363602d(fn);
    }
    return pret;
}
}   // namespace ns_TESRace_GetOwnerMorphGroupForPreset

// @f4 0x140604e20  shared/tesforms/character/TESRace.cpp:3737
namespace ns_TESRace_GetOwnerMorphGroupForPreset_SEX {
// TESRace::GetOwnerMorphGroupForPreset  // src: PDB 1.10.155

struct FaceRelatedData;  // src: PDB 1.10.155

struct TESRace {  // src: PDB 1.10.155
    char pad0[0x698];
    FaceRelatedData* pFaceRelatedData[2];
};

struct FaceRelatedData {  // src: PDB 1.10.155
    char pad0[0x38];
    void* pMorphGroupsA;
};

extern "C" void BSTArray_ForEach_lambda_a449e39f(void* morphGroups, void* visitor);

extern "C" void* TESRace_GetOwnerMorphGroupForPreset_SEX(const TESRace* pThis, int aeSex, unsigned int aPresetID)
{
    void* found = nullptr;

    auto visitor = [&aPresetID, &found](void* group) {
        if (group != nullptr && aPresetID != 0)
            found = group;
    };

    FaceRelatedData* faceData = (pThis)->pFaceRelatedData[aeSex];
    void* morphGroups = nullptr;
    if (faceData != nullptr)
        morphGroups = faceData->pMorphGroupsA;
    if (morphGroups != nullptr)
        BSTArray_ForEach_lambda_a449e39f(morphGroups, &visitor);

    return found;
}
}   // namespace ns_TESRace_GetOwnerMorphGroupForPreset_SEX

// @f4 0x140604e80  shared/tesforms/character/TESRace.cpp:3758
namespace ns_TESRace_GetOwnerMorphGroupForSlider {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // The index of the first element equal to the item, or -1.
    unsigned int GetItemIndex(const T& arItem) const
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < size && uiIndex == 0xffffffff; ++i)
        {
            if (static_cast<const T*>(data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};


// src: PC_PDB_2019 (BGSCharacterMorph::Group, 64 bytes: its slider IDs at 0x20)
class BGSCharacterMorph
{
public:
    class Group
    {
    public:
        char cName[0x20];
        BSTArray<unsigned int> SlidersA;
        unsigned short usPresetMaskID;
    };
};

// src: PC_PDB_2019 (TESRace, 1752 bytes: pFaceRelatedData[2] at 0x698)
class TESRace
{
public:
    // A race's face data for one sex (its morph groups at 0x38).
    struct FaceRelatedData
    {
        char cData[0x38];
        BSTArray<BGSCharacterMorph::Group*>* pMorphGroups;
    };

    const BGSCharacterMorph::Group* GetOwnerMorphGroupForSlider(SEX aeSex, unsigned int auiSliderID) const;

    char cTESRace[0x698];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

// The morph group of one sex's face data that owns the slider.
// src: PC_PDB_2019 0x140604e80
const BGSCharacterMorph::Group* TESRace::GetOwnerMorphGroupForSlider(SEX aeSex, unsigned int auiSliderID) const
{
    FaceRelatedData* pData = pFaceRelatedData[aeSex];
    if (!pData || !pData->pMorphGroups)
        return 0;

    const BSTArray<BGSCharacterMorph::Group*>& kGroups = *pData->pMorphGroups;
    for (BSTArray<BGSCharacterMorph::Group*>::const_iterator it = kGroups.begin(), itEnd = kGroups.end(); it != itEnd; ++it)
    {
        if ((*it)->SlidersA.GetItemIndex(auiSliderID) != 0xffffffff)
            return *it;
    }
    return 0;
}
}   // namespace ns_TESRace_GetOwnerMorphGroupForSlider

// @f4 0x140605480  shared/tesforms/character/TESRace.cpp:3912
namespace ns_TESRace_GetBodyMorphBoneModifierFilename {

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

// Sex names, "Male" and "Female".
extern const char* sexName[2];

// Builds the bone modifier text file path for this form and the given sex.
// src: reasoned name (formats the "%sBoneModifiers%s.txt" path)
void BuildBoneModifiersPath(TESForm* form, int aeSex, char* apBuffer, size_t auiBufferSize)
{
    FormatTextBuffer(apBuffer, auiBufferSize, "Meshes\\Actors\\Character\\CharacterAssets\\%sBoneModifiers%s.txt",
        form->GetFormEditorID(), sexName[aeSex]);
}
}   // namespace ns_TESRace_GetBodyMorphBoneModifierFilename

// @f4 0x140605a40  shared/tesforms/character/TESRace.cpp:4002
namespace ns_TESRace_GetBodyMorphBoneBaseScalesFilename {
class TESRace;
namespace BGSCharacterMorph {
enum WeightComponent {};
}
int BSsprintf(char *, unsigned __int64, char const *, ...);
char const * GetBodyMorphName(int);
class TESRace {
public:
    void GetBodyMorphBoneBaseScalesFilename(SEX aeSex, BGSCharacterMorph::WeightComponent aeComponent, char * apBuffer, unsigned __int64 auiBufferSize) const;
};

extern uint8_t* sexName;

// src: PC_PDB_2019 0x140605a40
void TESRace::GetBodyMorphBoneBaseScalesFilename(SEX aeSex, BGSCharacterMorph::WeightComponent aeComponent, char * apBuffer, unsigned __int64 auiBufferSize) const
{
    uint8_t *self = (uint8_t *)this;
    uint32_t a1 = (uint32_t)aeSex;
    uint32_t a2 = (uint32_t)aeComponent;
    char *v1;

    v1 = ((char *)(GetBodyMorphName(a2)));
    BSsprintf(apBuffer, auiBufferSize, (char const *)("Meshes\\Actors\\Character\\CharacterAssets\\%sBoneScales%s%s.txt"), ((*(uint64_t (**)(uint8_t *))(*(int64_t *)self + 0x1d0))(self)), (&sexName)[(int)a1], v1);
    return;
}
}   // namespace ns_TESRace_GetBodyMorphBoneBaseScalesFilename

// @f4 0x140606480  shared/tesforms/character/TESRace.cpp:4164
namespace ns_TESRace_GetFacialBoneRegionsFilename {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);


extern const char* sexName[];
extern const char str_Meshes_Actors_Character_CharacterAssets_2[];

class TESRace {
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetEditorID() const;
    void GetFacialBoneRegionsFilename(SEX aeSex, char* apBuffer, unsigned __int64 auiBufferSize) const;
};

// src: PC_PDB_2019 0x140606480
void TESRace::GetFacialBoneRegionsFilename(SEX aeSex, char* apBuffer, unsigned __int64 auiBufferSize) const
{
    FormatTextBuffer(apBuffer, auiBufferSize, str_Meshes_Actors_Character_CharacterAssets_2, GetEditorID(), sexName[aeSex]);
}
}   // namespace ns_TESRace_GetFacialBoneRegionsFilename

// @f4 0x1406064f0  shared/tesforms/character/TESRace.cpp:4174
namespace ns_TESRace_GetBodyMorphBoneModifiers {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSFixedString { uint64_t pData; };

namespace BGSCharacterMorph {
    struct BONE_MODIFIER_MIN_MAX { float fMinY; float fMinZ; float fMaxY; float fMaxZ; };
}


struct Entry { uint64_t key; void* value; Entry* next; };

struct BodyMorphData {
    uint8_t pad00[0x38];
    uint32_t unk38;
    uint32_t BoneModifiers_uiSize;
    uint8_t pad40[0x8];
    Entry* BoneModifiers_pTerminator;
    uint8_t pad50[0x8];
    Entry* BoneModifiers_pTable;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (BoneModifiers_pTable) {
            Entry* e = &BoneModifiers_pTable[hash & (BoneModifiers_uiSize - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != BoneModifiers_pTerminator);
            }
        }
        return result;
    }
};

class TESRace {
public:
    uint8_t pad00[0x6a8];
    BodyMorphData* pBodyMorphData[2];

    BGSCharacterMorph::BONE_MODIFIER_MIN_MAX* GetBodyMorphBoneModifiers(SEX aeSex, const BSFixedString& arBoneName) const;
};

// src: PC_PDB_2019 0x1406064f0
BGSCharacterMorph::BONE_MODIFIER_MIN_MAX* TESRace::GetBodyMorphBoneModifiers(SEX aeSex, const BSFixedString& arBoneName) const
{
    BGSCharacterMorph::BONE_MODIFIER_MIN_MAX* value = 0;
    BodyMorphData* table = pBodyMorphData[aeSex];
    if (table) {
        Entry* entry = table->find(arBoneName.pData);
        if (entry)
            value = static_cast<BGSCharacterMorph::BONE_MODIFIER_MIN_MAX*>(entry->value);
    }
    return value;
}
}   // namespace ns_TESRace_GetBodyMorphBoneModifiers

// @f4 0x140606590  shared/tesforms/character/TESRace.cpp:3623
namespace ns_TESRace_GetMorphPreset {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }
        T* operator->() const { return pItem; }

        T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};


class BGSTextureSet;

// src: PC_PDB_2019 (BGSCharacterMorph::Preset, 32 bytes; BGSCharacterMorph::Group, 64 bytes)
class BGSCharacterMorph
{
public:
    class Preset
    {
    public:
        BSFixedString Name;   // BGSLocalizedString
        BSFixedString cMorph;
        BGSTextureSet* pTextureSet;
        unsigned char cFlags;
        unsigned int uiID;
    };

    class Group
    {
    public:
        BSFixedString strName;
        BSTArray<Preset> PresetsA;
        BSTArray<unsigned int> SlidersA;
        unsigned short usPresetMaskID;
    };
};

// src: PC_PDB_2019 (TESRace, 1752 bytes: pFaceRelatedData[2] at 0x698)
class TESRace
{
public:
    // A race's face data for one sex (its morph groups at 0x38).
    struct FaceRelatedData
    {
        char cData[0x38];
        BSTArray<BGSCharacterMorph::Group*>* pMorphGroups;
    };

    BGSCharacterMorph::Preset* GetMorphPreset(unsigned int auiID) const;
    FaceRelatedData* GetFaceRelatedData(SEX aeSex) const { return pFaceRelatedData[aeSex]; }

    char cTESRace[0x698];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

// The lambda in TESRace.cpp: keeps the preset with the ID from a morph group.
class FindMorphPresetFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSCharacterMorph::Group* apGroup) const
    {
        for (BSTArray<BGSCharacterMorph::Preset>::iterator it = apGroup->PresetsA.begin(), itEnd = apGroup->PresetsA.end(); it != itEnd; ++it)
        {
            if (it->uiID == ruiID)
            {
                rpPreset = &*it;
                break;
            }
        }
        return rpPreset ? BSContainer::Stop : BSContainer::Continue;
    }

    const unsigned int& ruiID;
    BGSCharacterMorph::Preset*& rpPreset;
};

// The morph preset with the ID, from either sex's morph groups.
// src: PC_PDB_2019 0x140606590
BGSCharacterMorph::Preset* TESRace::GetMorphPreset(unsigned int auiID) const
{
    BGSCharacterMorph::Preset* pPreset = 0;
    for (unsigned int uiSex = 0; !pPreset && uiSex < SEX_COUNT; ++uiSex)
    {
        FaceRelatedData* pData = GetFaceRelatedData(static_cast<SEX>(uiSex));
        if (pData && pData->pMorphGroups)
        {
            const FindMorphPresetFunctor func = { auiID, pPreset };
            pData->pMorphGroups->ForEach(func);
        }
    }
    return pPreset;
}
}   // namespace ns_TESRace_GetMorphPreset

// @f4 0x140606660  shared/tesforms/character/TESRace.cpp:4337
namespace ns_TESRace_SetWrinkleMapPath {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* manager, int* initState);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct BSFixedString_606660 {
    char* data;
};

extern "C" BSFixedString_606660& BSFixedString_operator_shl(BSFixedString_606660& str, const char* value);

struct TESRaceFaceRelatedData {
    uint8_t pad00[0x60];
    BSFixedString_606660 name;
};

extern "C" TESRaceFaceRelatedData* TESRace_FaceRelatedData_ctor(TESRaceFaceRelatedData* object);

struct TESRaceFaceData {
    uint8_t pad00[0x698];
    TESRaceFaceRelatedData* entries[1];
};


class TESRace {
public:
    void SetWrinkleMapPath(SEX aSex, char const* apPath);
};

// src: PC_PDB_2019 0x140606660
void TESRace::SetWrinkleMapPath(SEX aSex, char const* apPath)
{
    TESRaceFaceData* faceData = (TESRaceFaceData*)this;
    TESRaceFaceRelatedData* data = faceData->entries[(int)aSex];
    if (!data) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        data = (TESRaceFaceRelatedData*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x68, 0, false);
        if (data)
            data = TESRace_FaceRelatedData_ctor(data);
        faceData->entries[(int)aSex] = data;
    }
    BSFixedString_operator_shl(data->name, apPath);
}
}   // namespace ns_TESRace_SetWrinkleMapPath

// @f4 0x1406066f0  shared/tesforms/character/TESRace.cpp:2080
namespace ns_TESRace_GetBipedObjectCount {
// Table of 32 pointer slots placed after an unnamed prefix of fields.
struct TESRace {
    unsigned char prefix[0x3d8];
    void* slots[32];
    uint32_t GetBipedObjectCount();
};

int BSFixedString_QLength(void** slot);

uint32_t TESRace::GetBipedObjectCount() {
    uint32_t matches = 0;
    for (uint32_t index = 0; index < 32; ++index) {
        if (BSFixedString_QLength(&slots[index]) != 0) {
            ++matches;
        }
    }
    return matches;
}
}   // namespace ns_TESRace_GetBipedObjectCount

// @f4 0x140606780  shared/tesforms/character/TESRace.cpp:2321
namespace ns_TESRace_SetFaceDetailsTextureSet {
struct BGSTextureSet;

struct BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct FaceRelatedData
{
    uint8_t pad0[0x8];
    BSTPointerArray* pTextureSets;
};

struct TESRace
{
    uint8_t pad0[0x698];
    FaceRelatedData* pFaceRelatedData[2];
    void SetFaceDetailsTextureSet(int aeSex, uint32_t auiIndex, BGSTextureSet* apTextureSet);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
void* TESRace_FaceRelatedData_ctor(FaceRelatedData*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
bool BSTArrayBase_SetAllocSize(void*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);

static inline BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>& MakeFunctor(
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f,
    void** outPtr)
{
    *outPtr = &f;
    return *(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>*)*outPtr;
}

void TESRace::SetFaceDetailsTextureSet(int aeSex, uint32_t auiIndex, BGSTextureSet* apTextureSet)
{
    if (apTextureSet == 0)
        return;

    FaceRelatedData* faceData = pFaceRelatedData[aeSex];
    if (faceData == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x68, 0, 0);
        if (mem != 0)
            faceData = (FaceRelatedData*)TESRace_FaceRelatedData_ctor((FaceRelatedData*)mem);
        else
            faceData = 0;

        pFaceRelatedData[aeSex] = faceData;
    }

    if (faceData->pTextureSets == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, 0);
        BSTPointerArray* arr = (BSTPointerArray*)mem;
        if (mem != 0)
        {
            BSTArrayHeapAllocator_ctor(arr);
            BSTArrayBase_ctor((BSTArrayBase*)arr);
        }
        else
        {
            arr = 0;
        }
        faceData->pTextureSets = arr;
    }

    uint32_t oldSize = faceData->pTextureSets->size;
    if (oldSize <= auiIndex)
    {
        BSTPointerArray* arr = faceData->pTextureSets;
        BSTArrayBase_SetAllocSize(&arr->size, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(arr), arr->capacity, auiIndex + 1, 8);

        uint32_t target = auiIndex - 1;
        uint32_t cur = oldSize + 1;
        if (cur < target)
        {
            uint64_t rem = (uint32_t)(target - cur);
            do
            {
                BSTPointerArray* curArr = faceData->pTextureSets;
                void* fPtr;
                uint32_t idx = curArr->AddUninitialized(MakeFunctor(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(curArr), &fPtr), curArr->capacity, 8);
                *(void**)fPtr = BSTArrayBase_IAllocatorFunctor_vftable;
                new (&((BGSTextureSet**)curArr->data)[idx]) BGSTextureSet*(0);
                --rem;
            } while (rem != 0);
        }

        BSTPointerArray* lastArr = faceData->pTextureSets;
        uint32_t idx = lastArr->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(lastArr), lastArr->capacity, 8);
        if (idx != 0xffffffff)
        {
            new (&((BGSTextureSet**)lastArr->data)[idx]) BGSTextureSet*(apTextureSet);
        }
    }
    else
    {
        ((BGSTextureSet**)faceData->pTextureSets->data)[auiIndex] = apTextureSet;
    }
}
}   // namespace ns_TESRace_SetFaceDetailsTextureSet

// @f4 0x140606970  shared/tesforms/character/TESRace.cpp:3060
namespace ns_TESRace_AddFaceDetailsTextureSet {
// The dynamic array created for one slot.  src: reasoned name
struct SlotList {
    char pad00[0x10];
    BSTArrayBase base;  // +0x10
};

// The control block created for one table slot.  src: reasoned name
struct SlotBlock {
    char pad00[8];
    SlotList* list;  // +0x08
};

// The table that owns the slots.  src: reasoned name
struct SlotTable {
    char pad000[0x698];
    SlotBlock* slots[1];  // +0x698
};

extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t align, bool flag);
extern "C" SlotBlock* TESRace_FaceRelatedData_ctor(SlotBlock* block);
extern "C" void BSTArrayHeapAllocator_ctor(void* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" void AddUnique_BGSTextureSet_BSTArrayHeapAllocator(SlotList* list, void* value);

// Returns the block of the indexed slot, creating it and its list on first
// use, then hands the value to the list.  src: reasoned name
void GetOrCreateSlot(SlotTable* self, int aeSex, void* apTextureSet)
{
    if (apTextureSet == NULL)
        return;

    SlotBlock** slot = &self->slots[aeSex];
    SlotBlock* block = *slot;
    if (block == NULL) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        SlotBlock* memory = (SlotBlock*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x68, 0, false);
        block = memory ? TESRace_FaceRelatedData_ctor(memory) : NULL;
        *slot = block;
    }

    if (block->list == NULL) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        SlotList* memory = (SlotList*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
        SlotList* list = memory;
        if (list != NULL) {
            BSTArrayHeapAllocator_ctor(list);
            BSTArrayBase_ctor(&list->base);
        } else {
            list = NULL;
        }
        block->list = list;
    }

    AddUnique_BGSTextureSet_BSTArrayHeapAllocator(block->list, &apTextureSet);
}
}   // namespace ns_TESRace_AddFaceDetailsTextureSet

// @f4 0x140606a70  shared/tesforms/character/TESRace.cpp:3106
namespace ns_TESRace_GetIsVampire {
// Returns the engine singleton.  src: reasoned name
extern "C" void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

// The object's virtual table.  src: reasoned name
struct InnerVtbl;

// The object's sub-object at +0x80.  src: reasoned name
struct Inner
{
    InnerVtbl* m_pVtbl;   // 0x00
};

// The virtual table.  src: reasoned name
struct InnerVtbl
{
    char pad000[8];
    bool (*m_pfn8)(Inner* self, void* a2, int a3);   // 0x08
};

// The singleton's state.  src: reasoned name
struct Singleton
{
    char pad000[0x8b0];
    void* m_p8b0;   // 0x8b0
};

// The object.  src: reasoned name
struct TESRace
{
    char pad000[0x80];
    Inner m_inner;   // 0x80
    bool GetIsVampire();
};

// Checks whether the sub-object accepts the singleton's value.
// src: reasoned name
bool TESRace::GetIsVampire()
{
    BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    Singleton* p = (Singleton*)BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    if (p->m_p8b0 == NULL)
        goto fail;

    Inner* inner = (Inner*)((char*)this + 0x80);
    if (!inner->m_pVtbl->m_pfn8(inner, p->m_p8b0, 0))
        goto fail;

    return true;
fail:
    return false;
}
}   // namespace ns_TESRace_GetIsVampire

// @f4 0x140606ac0  shared/tesforms/character/TESRace.cpp:2059
namespace ns_TESRace_SetFormEditorID {
// SetFormEditorID: TESRace, virtual function slot 59 (set editor ID). Copies a_name to a stack
// buffer; returns false when it already equals the current editor ID, otherwise stores it and
// returns true.

BSFixedString* BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
void BSFixedString_dtor(BSFixedString* a_string);
void BSFixedString_operator_shl(BSFixedString* a_string, const char* a_text);

class TESRace
{
public:
    virtual void Unk_00();

    bool SetFormEditorID(const char* a_name);

    unsigned char pad008[0x398];
    BSFixedString editorID;
};

bool TESRace::SetFormEditorID(const char* apEditorID)
{
    int length = static_cast<int>(strlen(apEditorID)) + 1;
    char* buffer = static_cast<char*>(_alloca(length));
    strcpy_s(buffer, length, apEditorID);
    BSFixedString name;
    bool same = editorID.pData == BSFixedString_ctor_char(&name, buffer)->pData;
    BSFixedString_dtor(&name);
    if (same) {
        return false;
    }
    BSFixedString_operator_shl(&editorID, buffer);
    return true;
}
}   // namespace ns_TESRace_SetFormEditorID

// @f4 0x140606de0  shared/tesforms/character/TESRace.cpp:2137
namespace ns_TESRace_GetMovementTypeSpeedOverrides {
class BGSMovementType;

namespace Movement
{
    struct MaxSpeeds
    {
        float Speeds[7][4];
    };
}

class TESRace
{
    struct MOVEMENT_SPEED_OVERRIDE
    {
        BGSMovementType const* pMoveType;
        Movement::MaxSpeeds SpeedData;
    };

    uint8_t pad00[0x618];
    struct
    {
        MOVEMENT_SPEED_OVERRIDE* data;
        uint8_t pad08[8];
        unsigned int size;
    } SpeedOverrideA;

    bool GetMovementTypeSpeedOverrides(BGSMovementType const* apMoveType, Movement::MaxSpeeds& arOutSpeeds) const;
};

// src: PC_PDB_2019 0x140606de0
bool TESRace::GetMovementTypeSpeedOverrides(BGSMovementType const* apMoveType, Movement::MaxSpeeds& arOutSpeeds) const
{
    unsigned int index = 0;
    bool found = false;
    while (index < SpeedOverrideA.size && !found)
    {
        const MOVEMENT_SPEED_OVERRIDE* overrides = SpeedOverrideA.data;
        if (overrides[index].pMoveType == apMoveType)
        {
            for (unsigned int speed = 0; speed < 7; ++speed)
                for (unsigned int direction = 0; direction < 4; ++direction)
                    arOutSpeeds.Speeds[speed][direction] =
                        overrides[index].SpeedData.Speeds[speed][direction];
            found = true;
        }
        ++index;
    }
    return found;
}
}   // namespace ns_TESRace_GetMovementTypeSpeedOverrides

// @f4 0x140606e80  shared/tesforms/character/TESRace.cpp:2156
namespace ns_TESRace_SetMovementTypeSpeedOverrides {
class BGSMovementType;

namespace Movement
{
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = 0.0f;
        }

        MaxSpeeds(const MaxSpeeds& arSpeeds)
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = arSpeeds.Speeds[i][j];
        }

        MaxSpeeds& operator=(const MaxSpeeds& arSpeeds)
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    Speeds[i][j] = arSpeeds.Speeds[i][j];
            return *this;
        }

        float Speeds[7][4];
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData() { return static_cast<T*>(this->data); }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiCapacity = this->capacity;
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (QData() + uiIndex) T(aItem);
        return uiIndex;
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiSize = size;
        uint32_t uiRemain = uiSize - auiIndex - auiCount;
        uint32_t uiMove = (uiRemain < auiCount) ? uiRemain : auiCount;
        MoveItems(QData(), auiIndex, uiSize - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

class TESRace
{
public:
    struct MOVEMENT_SPEED_OVERRIDE
    {
        BGSMovementType* pMoveType;
        Movement::MaxSpeeds OverrideData;
    };

    uint8_t pad000[0x618];
    BSTArray<MOVEMENT_SPEED_OVERRIDE> SpeedOverrideA;

private:
    void SetMovementTypeSpeedOverrides(BGSMovementType* apMoveType, const Movement::MaxSpeeds* apSpeeds);
};

// src: PC_PDB_2019 0x140606e80
void TESRace::SetMovementTypeSpeedOverrides(BGSMovementType* apMoveType, const Movement::MaxSpeeds* apSpeeds)
{
    uint32_t uiSize = SpeedOverrideA.size;
    Movement::MaxSpeeds* pFound = 0;
    uint32_t i = 0;
    for (; i < uiSize; ++i)
    {
        if (SpeedOverrideA.QData()[i].pMoveType == apMoveType)
        {
            pFound = &SpeedOverrideA.QData()[i].OverrideData;
            break;
        }
    }

    if (apSpeeds)
    {
        if (!pFound)
        {
            MOVEMENT_SPEED_OVERRIDE movedata;
            memset(&movedata.OverrideData, 0, sizeof(movedata.OverrideData));
            movedata.pMoveType = apMoveType;
            movedata.OverrideData = *apSpeeds;
            SpeedOverrideA.Add(movedata);
        }
        else
        {
            *pFound = *apSpeeds;
        }
    }
    else if (pFound)
    {
        SpeedOverrideA.RemoveFast(i);
    }
}
}   // namespace ns_TESRace_SetMovementTypeSpeedOverrides

// @f4 0x1406072b0  shared/tesforms/character/TESRace.cpp:2889
namespace ns_TESRace_FaceRelatedData_InitItem {

// Q14: stand-in for the engine's BSTArray template (its inline members are not in the shared headers)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(data)[auiIndex];
    }

    uint32_t QSize() const { return size; }

    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

        T* pItem;
    };

    T* beginPtr()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    iterator begin()
    {
        return iterator(beginPtr());
    }

    T* endPtr()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }

    iterator end()
    {
        return iterator(endPtr());
    }

    // Q14: the engine's inline remove (stand-in body)
    void Remove(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        if (size == auiCount)
        {
            if (data)
                size = 0;
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
};

TESFile* TESForm_GetFile(TESForm* apForm, int aiIndex);
void TESForm_AddCompileIndex(uint32_t& auiFormID, TESFile* apFile);
TESForm* TESForm_GetFormByNumericID(uint32_t auiFormID);


class BGSTextureSet : public TESForm
{
};

class BGSHeadPart : public TESForm
{
public:
    enum HeadPartType
    {
        HPT_MISC = 0
    };

    static bool GetMustHeadPartBeUnique(HeadPartType aeType);

    bool IsMale() const      { return (static_cast<unsigned int>(cFlags) >> 1) & 1; }
    bool IsFemale() const    { return (static_cast<unsigned int>(cFlags) >> 2) & 1; }
    bool IsExtraPart() const { return (static_cast<unsigned int>(cFlags) >> 3) & 1; }

    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk58;
    uint64_t pSwapForm;
    uint64_t unk68;
    int8_t cFlags;
    uint8_t unk71;
    uint8_t unk72;
    uint8_t unk73;
    HeadPartType QType() const { return eType; }

    HeadPartType eType;
};


class TESNPC : public TESForm
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    TESActorBaseData ActorBaseData;
};

namespace BGSCharacterTint
{
    namespace Template
    {
        class Entry
        {
        public:
            virtual ~Entry();
            virtual void Unk01();
            virtual void InitItem(TESForm* apOwnerForm);
        };

        class Group
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            BSTArray<Entry*> EntriesA;
        };

        class Groups : public BSTArray<Group*>
        {
        };
    }
}

namespace BGSCharacterMorph
{
    struct Preset
    {
        uint64_t unk00;
        uint64_t unk08;
        BGSTextureSet* pTextureSet;
        uint64_t unk18;
    };

    class Group
    {
    public:
        uint64_t unk00;
        BSTArray<Preset> PresetsA;
    };
}

class TESRace
{
public:
    struct FaceRelatedData
    {
        BGSCharacterTint::Template::Groups* pTintingTemplate;
        BSTArray<BGSTextureSet*>* pFaceDetailsTextureSetsA;
        BGSTextureSet* pDefaultFaceDetailsTextureSet;
        BSTArray<TESNPC*>* pPresetNPCsA;
        BSTArray<BGSColorForm*>* pAvailableHairColorsA;
        BGSColorForm* pDefaultHairColor;
        BSTArray<BGSHeadPart*>* pHeadPartsA;
        BSTArray<BGSCharacterMorph::Group*>* pMorphGroupsA;
        void* pFacialBoneRegionsA;
        void* pNeckFatFacialBoneRegion;
        NiPoint3 kNeckFatAdjustmentScales;
        BSFixedString WrinkleMapPath;

        void InitItem(TESForm* apOwnerForm, SEX aeSex);
    };
};

// Q14: the per-sex validity test as an inline helper (stand-in body)
static inline bool IsValidHeadPartForSex(BGSHeadPart* apHeadPart, SEX aeSex)
{
    bool bValid = (apHeadPart != 0);
    if (apHeadPart)
    {
        if (apHeadPart->IsExtraPart())
            return false;
        bool bSexOk = (aeSex == SEX_MALE) ? !apHeadPart->IsFemale() : !apHeadPart->IsMale();
        if (!bSexOk)
            return false;
    }
    return bValid;
}

// Q14: carries the owner form to the id-to-form helper (stand-in type)
struct InitContext
{
    TESForm** ppOwner;
};

// Q14: the id-to-form step shared by every member as one inline helper
template <class T>
static inline bool InitItemT(T*& arForm, uint32_t& aruiID, InitContext* apContext)
{
    aruiID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arForm));
    if (aruiID && *apContext->ppOwner)
    {
        TESForm_AddCompileIndex(aruiID, TESForm_GetFile(*apContext->ppOwner, -1));
        arForm = dynamic_cast<T*>(TESForm_GetFormByNumericID(aruiID));
        return arForm != 0;
    }
    return true;
}

// src: PC_PDB_2019 0x1406072b0
void TESRace::FaceRelatedData::InitItem(TESForm* apOwnerForm, SEX aeSex)
{
    InitContext kContext = { &apOwnerForm };
    InitContext* pContext = &kContext;
    uint32_t uitempint = 0;

    if (pHeadPartsA)
    {
        for (uint32_t i = 0; i < pHeadPartsA->QSize(); ++i)
        {
            if (!InitItemT((*pHeadPartsA)[i], uitempint, pContext))
            {
                pHeadPartsA->Remove(i);
                --i;
                continue;
            }

            bool bValid = true;
            if (BGSHeadPart::GetMustHeadPartBeUnique((*pHeadPartsA)[i]->QType()))
            {
                for (uint32_t j = 0; bValid && j < i; ++j)
                {
                    if ((*pHeadPartsA)[j]->eType == (*pHeadPartsA)[i]->eType)
                        bValid = false;
                }
            }
            if (bValid)
                bValid = IsValidHeadPartForSex((*pHeadPartsA)[i], aeSex);

            if (!bValid)
            {
                pHeadPartsA->Remove(i);
                --i;
            }
        }
    }

    InitItemT(pDefaultHairColor, uitempint, pContext);
    InitItemT(pDefaultFaceDetailsTextureSet, uitempint, pContext);

    if (pFaceDetailsTextureSetsA)
    {
        for (int i = 0; i < static_cast<int>(pFaceDetailsTextureSetsA->QSize()); ++i)
        {
            uint32_t uiid = 0;
            if (!InitItemT((*pFaceDetailsTextureSetsA)[i], uiid, pContext))
            {
                pFaceDetailsTextureSetsA->Remove(i);
                --i;
            }
        }
    }

    if (pTintingTemplate)
    {
        for (auto* pGroup : *pTintingTemplate)
        {
            for (auto* pEntry : pGroup->EntriesA)
            {
                pEntry->InitItem(apOwnerForm);
            }
        }
    }

    if (pPresetNPCsA)
    {
        for (uint32_t i = 0; i < pPresetNPCsA->QSize(); ++i)
        {
            uint32_t uiid = 0;
            if (!InitItemT((*pPresetNPCsA)[i], uiid, pContext))
            {
                pPresetNPCsA->Remove(i);
                --i;
            }
            else
            {
                (*pPresetNPCsA)[i]->ActorBaseData.SetFlagBit(4, true, true);
            }
        }
    }

    if (pAvailableHairColorsA)
    {
        for (uint32_t i = 0; i < pAvailableHairColorsA->QSize(); ++i)
        {
            uint32_t uiid = 0;
            if (!InitItemT((*pAvailableHairColorsA)[i], uiid, pContext))
            {
                pAvailableHairColorsA->Remove(i);
                --i;
            }
        }
    }

    if (pMorphGroupsA)
    {
        for (auto* pGroup : *pMorphGroupsA)
        {
            for (auto& preset : pGroup->PresetsA)
            {
                uint32_t uiid;
                InitItemT(preset.pTextureSet, uiid, pContext);
            }
        }
    }
}
}   // namespace ns_TESRace_FaceRelatedData_InitItem

// @f4 0x140607920  shared/tesforms/character/TESRace.cpp:3007
namespace ns_TESRace_FaceRelatedData_ValidateData {

class BGSHeadPart : public TESForm {
public:
  char partData[0x70 - sizeof(TESForm)];
  char flags;
  int type;
  bool isExtraPart() const { return ((static_cast<unsigned>(flags) >> 3) & 1) != 0; }
  bool canBeSex(int sex) const {
    if (sex == 0)
      return !((static_cast<unsigned>(flags) >> 2) & 1);
    return !((static_cast<unsigned>(flags) >> 1) & 1);
  }
};

extern bool BGSHeadPart_GetMustHeadPartBeUnique(int aeType);

template <class T> struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *&at(unsigned i) const { return static_cast<T **>(data)[i]; }
  void removeAt(unsigned i) {
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, i, i + 1, size - i - 1, sizeof(T *));
      --size;
    }
  }
};

class TESRace {
public:
  struct FaceRelatedData {
    void *pTintingTemplate;
    void *pFaceDetailsTextureSetsA;
    void *pDefaultFaceDetailsTextureSet;
    void *pPresetNPCsA;
    void *pAvailableHairColorsA;
    void *pDefaultHairColor;
    PtrArray<BGSHeadPart> *pHeadPartsA;
    void ValidateData(TESForm *apOwnerForm, SEX aeSex);
  };
};

// src: PC_PDB_2019 0x140607920
void TESRace::FaceRelatedData::ValidateData(TESForm *apOwnerForm, SEX aeSex) {
  bool bAdd = true;
  if (pHeadPartsA) {
    for (unsigned i = 0; i < pHeadPartsA->size; ++i) {
      int type = pHeadPartsA->at(i)->type;
      if (BGSHeadPart_GetMustHeadPartBeUnique(type)) {
        for (unsigned j = 0; bAdd && j < i; ++j)
          if (pHeadPartsA->at(j)->type == pHeadPartsA->at(i)->type)
            bAdd = false;
      }
      bool bRemove = false;
      if (!bAdd) {
        bRemove = true;
      } else {
        BGSHeadPart *p = pHeadPartsA->at(i);
        bool bValid = p != 0;
        if (p && (p->isExtraPart() || !p->canBeSex(aeSex)))
          bValid = false;
        if (!bValid)
          bRemove = true;
      }
      if (bRemove) {
        bAdd = false;
        pHeadPartsA->removeAt(i);
        --i;
      } else {
        bAdd = true;
      }
    }
  }
}
}   // namespace ns_TESRace_FaceRelatedData_ValidateData

// @f4 0x140607b20  shared/tesforms/character/TESRace.cpp:4329
namespace ns_TESRace_BodyMorphData_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSFixedString_dtor(void* string);    // destroys a string

// One entry of a named-block map (24 bytes): its name, a heap block and the chain link.
struct M7B20Entry {
    void* name;            // 00
    void* block;           // 08
    M7B20Entry* next;      // 10
};

// A map of names to heap blocks.
struct M7B20Map {
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    uint32_t goodCount;      // 0C
    char unk10[0x10];        // 10
    M7B20Entry* entries;     // 20
    char unk28[0x08];        // 28
};

// The owner of the two maps.
struct BodyMorphData {
    void* unk00;             // 00
    M7B20Map first;          // 08
    M7B20Map second;         // 38
};

void BSTScatterTableBase_dtor_BONE_MODIFIER_MIN_MAX(M7B20Map* map);   // frees the second map's table
void BSTScatterTableBase_dtor_BoneBaseScales(M7B20Map* map);   // frees the first map's table

// Empties a map: frees every live entry's block and name, then marks every slot free.
__forceinline void M7B20Clear(M7B20Map* map)
{
    M7B20Entry* entry = map->entries;
    if (entry) {
        uint32_t remaining = map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                void* block = entry->block;
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(block, false);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->goodCount = map->capacity;
}

// src: reasoned name (clears two named-block maps; the real name is not known yet).
// Empties both maps, then frees their tables.
void TESRace_BodyMorphData_dtor(BodyMorphData* owner)
{
    M7B20Map* first = &owner->first;
    M7B20Clear(first);
    M7B20Map* second = &owner->second;
    M7B20Clear(second);
    BSTScatterTableBase_dtor_BONE_MODIFIER_MIN_MAX(second);
    BSTScatterTableBase_dtor_BoneBaseScales(first);
}
}   // namespace ns_TESRace_BodyMorphData_dtor

// @f4 0x140607c60  shared/tesforms/character/TESRace.cpp:3556
namespace ns_TESRace_QueueModelsImpl {
struct InstanceData;
struct BGSTextureSet;
enum TaskPriority { normalPriority };

struct BGSPreloadable {
    virtual ~BGSPreloadable();
    virtual unsigned GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(void*, void*);
    virtual void CopyComponent(void*);
    virtual void QueueModelsImpl(void* queued, TaskPriority priority, QueuedFile* file,
                                 const InstanceData* instance);
};
struct BGSDebris {
    void* formData[4];
    BGSPreloadable preload;
};
struct BGSImpactDataSet {
    void* formData[4];
    BGSPreloadable preload;
};
struct BGSExplosion {
    void* boundObjectData[24];
    BGSPreloadable preload;
};
struct BGSBodyPart {
    char dismembermentData[0x140];
    BGSTextureSet* pMeatCapTextureSet;
    BGSTextureSet* pMeatCollarTextureSet;
};
struct BGSBodyPartData {
    void* modelData[11];
    BGSBodyPart* parts[26];
};
extern BGSBodyPartData* BGSBodyPartData_pDefaultBodyPartData;
extern void BGSTextureSet_QueueTextureSet(BGSTextureSet*, TaskPriority, QueuedFile*, const InstanceData*);

struct RaceFormComponents {
    virtual ~RaceFormComponents();
    char formComponents[0xb0];
};
struct TESRace : RaceFormComponents, BGSPreloadable {
    virtual void QueueModelsImpl(void* queued, TaskPriority priority, QueuedFile* file,
                                 const InstanceData* instance);
    char skeletonModels[4][0x30];
    char movementAndBodyParameters[0x88];
    BGSExplosion* crippleExplosion;
    BGSDebris* crippleDebris;
    struct BGSImpactDataSet* crippleImpact;
    float crippleScale;
    int crippleCounts;
    BGSExplosion* dismemberExplosion;
    BGSDebris* dismemberDebris;
    BGSImpactDataSet* dismemberImpact;
    float dismemberScale;
    int dismemberCounts;
    BGSExplosion* explosion;
    BGSDebris* explosionDebris;
    BGSImpactDataSet* explosionImpact;
    float explosionScale;
    int explosionCounts;
    BGSExplosion* subsegmentExplosion;
    char textureAndBehaviorModels[0x108];
    BGSBodyPartData* bodyParts;
    void* soundAndMaterialData[7];
    BGSTextureSet* meatCap;
    BGSTextureSet* meatCollar;
};

// src: RTTI TESRace and the BGSPreloadable QueueModelsImpl slot
void TESRace::QueueModelsImpl(void* arQueued, TaskPriority aePriority,
                   QueuedFile* apParent, const InstanceData* instance) {
    if (explosionDebris)
        explosionDebris->preload.QueueModelsImpl(arQueued, aePriority, apParent, 0);
    if (explosion)
        explosion->preload.QueueModelsImpl(arQueued, aePriority, apParent, 0);
    if (dismemberDebris)
        dismemberDebris->preload.QueueModelsImpl(arQueued, aePriority, apParent, 0);
    if (dismemberExplosion)
        dismemberExplosion->preload.QueueModelsImpl(arQueued, aePriority, apParent, 0);
    if (dismemberImpact)
        dismemberImpact->preload.QueueModelsImpl(arQueued, aePriority, apParent, 0);
    if (crippleDebris)
        crippleDebris->preload.QueueModelsImpl(arQueued, aePriority, apParent, 0);
    if (crippleExplosion)
        crippleExplosion->preload.QueueModelsImpl(arQueued, aePriority, apParent, 0);
    if (crippleImpact)
        crippleImpact->preload.QueueModelsImpl(arQueued, aePriority, apParent, 0);
    if (explosionImpact)
        explosionImpact->preload.QueueModelsImpl(arQueued, aePriority, apParent, 0);
    if (subsegmentExplosion)
        subsegmentExplosion->preload.QueueModelsImpl(arQueued, aePriority, apParent, 0);
    if (meatCap) BGSTextureSet_QueueTextureSet(meatCap, aePriority, apParent, 0);
    if (meatCollar) BGSTextureSet_QueueTextureSet(meatCollar, aePriority, apParent, 0);
    BGSBodyPartData* data = bodyParts ? bodyParts : BGSBodyPartData_pDefaultBodyPartData;
    if (data) {
        for (unsigned i = 0; i < 26; ++i) {
            BGSBodyPart* part = data->parts[i];
            if (part) {
                if (part->pMeatCapTextureSet) BGSTextureSet_QueueTextureSet(part->pMeatCapTextureSet, aePriority, apParent, 0);
                if (part->pMeatCollarTextureSet) BGSTextureSet_QueueTextureSet(part->pMeatCollarTextureSet, aePriority, apParent, 0);
            }
        }
    }
}
}   // namespace ns_TESRace_QueueModelsImpl

// @f4 0x140607ec0  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_TESRace_lambda_3c743d7c_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int TESRace_lambda_3c743d7c_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESRace_lambda_3c743d7c_operator_call

// @f4 0x140607ef0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int TESRace_lambda_3c743d7c_helper_func_cdecl(BGSBaseAlias* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140607fb0  shared/tesforms/character/TESRace.cpp:311
namespace ns_TESRace_lambda_883289dd_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void BGSPropertySheet_SetPropertyValue(unsigned __int64, unsigned __int64, float);

unsigned int TESRace_lambda_883289dd_operator_call(Object* apThis, unsigned __int64 arInfo)
{
	BGSPropertySheet_SetPropertyValue(apThis->u0 + 0xa8, arInfo, 0.0f);
	return BSContainer::Continue;
}
}   // namespace ns_TESRace_lambda_883289dd_operator_call

// @f4 0x140607ff0  shared/tesforms/character/TESRace.cpp:1111
namespace ns_TESRace_lambda_25fa3dc7_operator_call {
class TESFile;

// A game form.  src: RTTI (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formID);
};

// A keyword form.  src: RTTI (BGSKeyword)
class BGSKeyword : public TESForm {
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray of keywords.
struct Unknown_Array {
    BGSKeyword*& operator[](uint32_t index) const { return static_cast<BGSKeyword**>(allocator.data)[index]; }

    void Add(BGSKeyword* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BGSKeyword*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSKeyword**>(allocator.data) + index) BGSKeyword*(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The lambda that resolves a race's keywords: it captures the form whose file the keyword ids were read from.
struct Unknown {
    // Copies the keywords into the output array; while the form is being loaded, the entries still hold form ids,
    // which are resolved through the form's file first and dropped when they name no keyword.
    // src: PC_PDB_2019 0x140607ff0
    void TESRace_lambda_25fa3dc7_operator_call(const Unknown_Array& arKeywordToInitA, Unknown_Array& arOutputA) const;

    TESForm* form;
};

void Unknown::TESRace_lambda_25fa3dc7_operator_call(const Unknown_Array& arKeywordToInitA, Unknown_Array& arOutputA) const
{
    for (uint32_t i = 0; i < arKeywordToInitA.base.size; ++i) {
        BGSKeyword* keyword = arKeywordToInitA[i];
        TESForm* owner = form;
        uint32_t uitemp = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(keyword));
        if (uitemp && owner) {
            TESForm::AddCompileIndex(uitemp, owner->GetFile(-1));
            keyword = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(uitemp));
            if (!keyword) {
                continue;
            }
        }
        arOutputA.Add(keyword);
    }
}
}   // namespace ns_TESRace_lambda_25fa3dc7_operator_call

// @f4 0x140608160  shared/tesforms/character/TESRace.cpp:2950
namespace ns_TESRace_lambda_dd857c46_operator_call {
extern "C" {
    typedef void (*VFn_vtable_offset10)(void* param_rcx, void* param_rdx);
}

struct TESRace_lambda_dd857c46_operator_call_Object {
    void* vtable;
    uint8_t unk08[0x8];
    VFn_vtable_offset10 func;
};

int32_t TESRace_lambda_dd857c46_operator_call(void* self, void* apEntry)
{
    TESRace_lambda_dd857c46_operator_call_Object* obj_rdx = (TESRace_lambda_dd857c46_operator_call_Object*)apEntry;
    void* vtable_ptr = *(void**)obj_rdx;
    void* param_rcx_deref = *(void**)self;
    void* param_rcx_deref_2 = *(void**)param_rcx_deref;

    VFn_vtable_offset10* vtable = (VFn_vtable_offset10*)vtable_ptr;
    vtable[0x10 / 8](apEntry, param_rcx_deref_2);

    return BSContainer::Continue;
}
}   // namespace ns_TESRace_lambda_dd857c46_operator_call

// @f4 0x1406081b0  shared/tesforms/character/TESRace.cpp:3597
namespace ns_TESRace_lambda_d1f4dbee_operator_call {
// The owner keeps two destination lists near the end of its record. Stand-in
// fields are declared by name at their offsets.  src: reasoned name
struct BatchOwner {
    void* unused000;  // +0x000
    void* unused008;  // +0x008
    void* unused010;  // +0x010
    void* unused018;  // +0x018
    void* unused020;  // +0x020
    void* unused028;  // +0x028
    void* unused030;  // +0x030
    void* unused038;  // +0x038
    void* unused040;  // +0x040
    void* unused048;  // +0x048
    void* unused050;  // +0x050
    void* unused058;  // +0x058
    void* unused060;  // +0x060
    void* unused068;  // +0x068
    void* unused070;  // +0x070
    void* unused078;  // +0x078
    void* unused080;  // +0x080
    void* unused088;  // +0x088
    void* unused090;  // +0x090
    void* unused098;  // +0x098
    void* unused0A0;  // +0x0A0
    void* unused0A8;  // +0x0A8
    void* unused0B0;  // +0x0B0
    void* unused0B8;  // +0x0B8
    void* unused0C0;  // +0x0C0
    void* unused0C8;  // +0x0C8
    void* unused0D0;  // +0x0D0
    void* unused0D8;  // +0x0D8
    void* unused0E0;  // +0x0E0
    void* unused0E8;  // +0x0E8
    void* unused0F0;  // +0x0F0
    void* unused0F8;  // +0x0F8
    void* unused100;  // +0x100
    void* unused108;  // +0x108
    void* unused110;  // +0x110
    void* unused118;  // +0x118
    void* unused120;  // +0x120
    void* unused128;  // +0x128
    void* unused130;  // +0x130
    void* unused138;  // +0x138
    void* primaryList;    // +0x140
    void* secondaryList;  // +0x148
};

// A counted batch of entries handed to the owner.  src: reasoned name
struct EntryBatch {
    uint32_t count;  // +0x00
    void* entries;   // +0x08

    // Copies this batch into both of the owner's destination lists.  src: reasoned name
    bool DistributeTo(BatchOwner* owner);
};

extern "C" void BGSTextureSet_QueueTextureSet(void* list, uint32_t count, void* entries, uint32_t flags);

bool EntryBatch::DistributeTo(BatchOwner* arPart) {
    if (arPart->primaryList) {
        BGSTextureSet_QueueTextureSet(arPart->primaryList, count, entries, 0);
    }
    if (arPart->secondaryList) {
        BGSTextureSet_QueueTextureSet(arPart->secondaryList, count, entries, 0);
    }
    return true;
}
}   // namespace ns_TESRace_lambda_d1f4dbee_operator_call

// @f4 0x1406083e0  shared/tesforms/character/TESRace.cpp:3855
namespace ns_TESRace_lambda_f9b0a358_operator_call {
class MemoryManager;
void TESRace_lambda_f9b0a358_operator_call(int64_t *a1);
class MemoryManager {
    friend void TESRace_lambda_f9b0a358_operator_call(int64_t *a1);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void TESRace_BodyMorphData_dtor(uint8_t *);

void BSFixedString_dtor(uint8_t *);

inline uint8_t *&Slot_TESRace_lambda_f9b0a358_operator_call(int64_t *a1)
{
    return *(uint8_t **)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8);
}

void TESRace_lambda_f9b0a358_operator_call(int64_t *a1)
{
    int64_t v1;
    uint8_t *v2;
    uint8_t *self;
    uint8_t *this_00;
    int v3;

    v1 = *(int64_t *)(*a1 + 0x6a8 + (int64_t)*(int *)a1[1] * 8);
    if (v1 != 0) {
        this_00 = *(uint8_t **)(v1 + 0x58);
        if (this_00 != (uint8_t *)0x0) {
            v3 = *(int *)(v1 + 0x3c);
            while (v3 != 0) {
                v3 = v3 + -1;
                if (*(int64_t *)(this_00 + 0x10) != 0) {
                    v2 = *(uint8_t **)(this_00 + 8);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                    }
                    ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v2), false);
                    *(uint64_t *)(this_00 + 0x10) = 0;
                    BSFixedString_dtor(this_00);
                }
                this_00 = this_00 + 0x18;
            }
        }
        else {
            *(uint32_t *)(v1 + 0x3c) = 0;
        }
        *(uint32_t *)(v1 + 0x40) = *(uint32_t *)(v1 + 0x3c);
        *(uint32_t *)(v1 + 0x44) = *(uint32_t *)(v1 + 0x3c);
        if (*(int *)(Slot_TESRace_lambda_f9b0a358_operator_call(a1) + 0xc) - *(int *)(Slot_TESRace_lambda_f9b0a358_operator_call(a1) + 0x10) == 0) {
            self = Slot_TESRace_lambda_f9b0a358_operator_call(a1);
            if (self != (uint8_t *)0x0) {
                TESRace_BodyMorphData_dtor(self);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                }
                ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(self), false);
            }
            Slot_TESRace_lambda_f9b0a358_operator_call(a1) = 0;
        }
    }
    return;
}
}   // namespace ns_TESRace_lambda_f9b0a358_operator_call

// @f4 0x140608540  shared/tesforms/character/TESRace.cpp:3921
namespace ns_TESRace_lambda_310336ca_operator_call {
void TESRace_lambda_310336ca_operator_call(int64_t *a1);

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void TESRace_BodyMorphData_dtor(uint8_t *);

void MemoryManager_UpdateInitState(char *, uint32_t *);
void BSFixedString_dtor(uint8_t *);

inline bool IsEmpty(uint8_t *p)
{
    return *(int *)(p + 0x3c) == *(int *)(p + 0x40);
}

inline void DeleteEntry(uint8_t *p)
{
    if (p != (uint8_t *)0x0) {
        TESRace_BodyMorphData_dtor(p);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((char *)(&MemoryManager_Instance_cbuffer),(uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(p), false);
    }
}

void TESRace_lambda_310336ca_operator_call(int64_t *self)
{
    int64_t v1;
    uint8_t *v2;
    uint8_t *this_00;
    int v3;

    v1 = *(int64_t *)(*self + 0x6a8 + (int64_t)*(int *)self[1] * 8);
    if (v1 != 0) {
        this_00 = *(uint8_t **)(v1 + 0x28);
        if (this_00 != (uint8_t *)0x0) {
            v3 = *(int *)(v1 + 0xc);
            while (v3 != 0) {
                v3 = v3 + -1;
                if (*(int64_t *)(this_00 + 0x10) != 0) {
                    v2 = *(uint8_t **)(this_00 + 8);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState((char *)(&MemoryManager_Instance_cbuffer),(uint32_t *)&MemoryManager_Instance_uiinitFence);
                    }
                    ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v2), false);
                    *(uint64_t *)(this_00 + 0x10) = 0;
                    BSFixedString_dtor(this_00);
                }
                this_00 = this_00 + 0x18;
            }
        }
        else {
            *(uint32_t *)(v1 + 0xc) = 0;
        }
        *(uint32_t *)(v1 + 0x10) = *(uint32_t *)(v1 + 0xc);
        *(uint32_t *)(v1 + 0x14) = *(uint32_t *)(v1 + 0xc);
        if (*(int *)(*(uint8_t **)(*self + 0x6a8 + (int64_t)*(int *)self[1] * 8) + 0x3c) - *(int *)(*(uint8_t **)(*self + 0x6a8 + (int64_t)*(int *)self[1] * 8) + 0x40) == 0) {
            DeleteEntry(*(uint8_t **)(*self + 0x6a8 + (int64_t)*(int *)self[1] * 8));
            *(uint64_t *)(*self + 0x6a8 + (int64_t)*(int *)self[1] * 8) = 0;
        }
    }
    return;
}
}   // namespace ns_TESRace_lambda_310336ca_operator_call

// @f4 0x140608780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRace_lambda_ac5f70a0_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESRace_lambda_ac5f70a0_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESRace_lambda_ac5f70a0_operator_call

// @f4 0x140608800  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRace_lambda_b132adad_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRace_lambda_b132adad_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESRace_lambda_b132adad_operator_call

// @f4 0x140608880  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRace_lambda_d366d922_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESRace_lambda_d366d922_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(&BSTSingletonSDMBase_pinstanceS_TRI->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESRace_lambda_d366d922_operator_call

// @f4 0x140608900  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRace_lambda_1ab77c02_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESRace_lambda_1ab77c02_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESRace_lambda_1ab77c02_operator_call

// @f4 0x140608990  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRace_lambda_abee441b_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESRace_lambda_abee441b_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESRace_lambda_abee441b_operator_call

// @f4 0x1406089e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRace_lambda_abee441b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESRace_lambda_abee441b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESRace_lambda_abee441b_helper_func_cdecl

// @f4 0x140608a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRace_lambda_cacd1e6b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESRace_lambda_cacd1e6b_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRace_lambda_cacd1e6b_operator_call

// @f4 0x140608a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRace_lambda_cacd1e6b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESRace_lambda_cacd1e6b_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRace_lambda_cacd1e6b_helper_func_cdecl

// @f4 0x140608af0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRace_lambda_422f8350_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(DispatchSink* sink, Record* record);

bool TESRace_lambda_422f8350_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_TRI;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESRace_lambda_422f8350_operator_call

// @f4 0x140608b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRace_lambda_422f8350_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESRace_lambda_422f8350_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESRace_lambda_422f8350_helper_func_cdecl

// @f4 0x140608bc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRace_lambda_3c077d4d_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESRace_lambda_3c077d4d_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESRace_lambda_3c077d4d_operator_call

// @f4 0x140608c10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRace_lambda_3c077d4d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESRace_lambda_3c077d4d_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESRace_lambda_3c077d4d_helper_func_cdecl

// @f4 0x140608ce0  shared/ai/ActorValue.h:345
namespace ns_TESRace_lambda_2bb257a6_operator_call {
struct Target
{
    char pad000[0x16c];
    uint32_t flags;         // 0x16c
    uint32_t type;          // 0x170

    bool IsDisabled() const { return (flags >> 1) & 1; }
};

struct Source
{
    uint32_t type;          // 0x00
};

struct Owner
{
    char pad000[0xa8];
    char member[1];         // 0xa8
};

struct Holder
{
    Owner* owner;     // 0x00
};

void BGSPropertySheet_SetPropertyValue(void* member, Target* target, float value);

struct Context
{
    Source* source;   // 0x00
    Holder* holder;   // 0x08
};

int TESRace_lambda_2bb257a6_operator_call(Context* context, Target* apForm)
{
    if (apForm)
    {
        uint32_t type = context->source->type;
        if (type == 10 || apForm->type == type)
        {
            if (!apForm->IsDisabled())
                BGSPropertySheet_SetPropertyValue(context->holder->owner->member, apForm, 0.0f);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESRace_lambda_2bb257a6_operator_call

// @f4 0x140608d50  shared/tesforms/character/TESRace.h:910
namespace ns_TESRace_lambda_d338042d_operator_call {
struct IdentifiedEntry {
    uint8_t unknown00[0x1c];
    uint16_t id;
};

struct IdentifiedEntryList {
    uint8_t unknown00[0x10];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;

    struct Iterator {
        IdentifiedEntry** current;
        Iterator(IdentifiedEntry** at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        IdentifiedEntry* operator*() const { return *current; }
    };

    Iterator begin() { return Iterator(entryCount.size == 0 ? 0 : static_cast<IdentifiedEntry**>(entries.data)); }
    Iterator end() { return Iterator(entryCount.size == 0 ? 0 : static_cast<IdentifiedEntry**>(entries.data) + entryCount.size); }
};

struct FindEntryByIdQuery {
    const uint16_t* id;
    IdentifiedEntry** found;
};

struct FindEntryByIdVisitor {
    uint32_t* keepGoing;
    FindEntryByIdQuery* query;

    uint32_t Visit(IdentifiedEntryList* list);
};

// src: reasoned name (scans the list for the entry with the wanted id; keeps going while nothing is found)
uint32_t FindEntryByIdVisitor::Visit(IdentifiedEntryList* apGroup)
{
    uint32_t* result = keepGoing;
    FindEntryByIdQuery* search = query;
    for (IdentifiedEntryList::Iterator it = apGroup->begin(), end = apGroup->end(); it != end; ++it) {
        IdentifiedEntry* entry = *it;
        if (entry->id == *search->id)
            *search->found = entry;
        *result = *search->found == 0;
        if (*result != 1)
            break;
    }
    return *keepGoing;
}
}   // namespace ns_TESRace_lambda_d338042d_operator_call

// @f4 0x140608df0  shared/tesforms/character/BGSCharacterTint.h:220
namespace ns_TESRace_lambda_df889c68_operator_call {
typedef uint64_t code_t(...);

struct Array
{
    uint64_t** data;    // +0x10
    uint32_t capacity;  // +0x18
    uint32_t reserved;  // +0x1c
    uint32_t size;      // +0x20
    bool empty() const { return size == 0; }
    uint64_t** begin() const { return empty() ? 0 : data; }
    uint64_t** end() const { return empty() ? 0 : data + size; }
};

uint64_t TESRace_lambda_df889c68_operator_call(uint64_t* self, void* apGroup)
{
    Array* arr = (Array*)((uint8_t*)apGroup + 0x10);
    uint64_t* target = (uint64_t*)*self;
    uint64_t result = 1;
    for (uint64_t* element : *arr)
    {
        ((code_t**)*element)[2](element, *(uint64_t*)*target);
    }
    return result;
}
}   // namespace ns_TESRace_lambda_df889c68_operator_call

// @f4 0x140608fd0  bscore/BSTArray.inl:629
namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_Add_BGSEquipSlot {
struct Element
{
    void* object;
    uint64_t name;
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct VtableSlot
{
    void* vtable;
};

extern "C" int BSFixedString_QEmptyString_local_static_guard;
extern "C" char str_empty;
extern "C" uint64_t BSFixedString_QEmptyString_empty;
extern "C" void* atexit_BSFixedString_QEmptyString_empty;
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable;

extern "C" void BSFixedString_ctor_char(void* dest, const char* text);
extern "C" void BSFixedString_ctor_2(void* dest, const void* src);
extern "C" void atexit_atonexit(void* target);

uint32_t BSTArray_EquipSlotData_BSTArrayHeapAllocator_Add_BGSEquipSlot(ElementArray* array, void* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(Element));
    reinterpret_cast<VtableSlot*>(&allocator)->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != uint32_t(-1))
    {
        Element* element = static_cast<Element*>(array->data) + index;
        if (element != 0)
        {
            if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
            {
                BSFixedString_QEmptyString_local_static_guard |= 1;
                BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
                atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
            }
            element->object = aP0;
            BSFixedString_ctor_2(&element->name, &BSFixedString_QEmptyString_empty);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_Add_BGSEquipSlot

// @f4 0x1406090a0  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_char_TESRace {
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" void BSFixedString_ctor_char(void* self, const char* str);
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable;

struct BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_char_TESRace_Array {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" uint32_t BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_char_TESRace(BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_char_TESRace_Array* self, const char* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    *reinterpret_cast<void**>(&functor) = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    uint32_t index = BSTArrayBase_AddUninitialized(reinterpret_cast<BSTArrayBase*>(&self->size), functor, self->capacity, 8);
    *reinterpret_cast<void**>(&functor) = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        void* elem = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 8;
        if (elem != nullptr) {
            BSFixedString_ctor_char(elem, aP0);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_char_TESRace

// @f4 0x140609160  bscore/BSTArray.inl:629
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESObjectWEAP_TESRace {
// addr: 0x140609160
// src: public symbol BSTArray Add of a keyword form base pointer, PC_PDB_2019 0x140609160
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern "C" unsigned int BSTArrayBase_AddUninitialized(void*, void*, unsigned int, unsigned int);

struct TESObjectWEAP {
    char pad[0x158];
    IKeywordFormBase keywordBase;
};

struct AllocatorFunctor {
    void* vtbl;
    void* allocator;
};

struct KeywordArray {
    void* allocator;
    const IKeywordFormBase** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

unsigned int BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESObjectWEAP(KeywordArray* self, const TESObjectWEAP* aP0) {
    AllocatorFunctor functor;
    functor.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = self;
    unsigned int idx = BSTArrayBase_AddUninitialized(&self->size, &functor, self->capacity, 8);
    if (idx != 0xffffffff) {
        new (&self->data[idx]) const IKeywordFormBase*(aP0 ? &aP0->keywordBase : 0);
    }
    return idx;
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESObjectWEAP_TESRace

// @f4 0x1406091e0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_TESRace {
// src: reasoned -- the engine array's append: the allocator's capacity is handed to
// BSTArrayBase::AddUninitialized and the new index is left in eax.
class IntArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t BSTArray_Add_TESRace(int value);
};

uint32_t IntArray::BSTArray_Add_TESRace(int aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(int));
    if (index != UINT32_MAX) {
        int* slot = static_cast<int*>(data) + index;
        if (slot)
            *slot = aP0;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_TESRace

// @f4 0x140609240  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BGSTextureSet_BSTArrayHeapAllocator {
// Adds a pointer to an array unless it is already there; returns the pointer's index (or -1 when it could not be
// added).

struct PointerArray
{
	uint32_t AddUnique_BGSTextureSet_BSTArrayHeapAllocator(void* const& a_item);

	uint32_t PushBack(void* const& a_item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF) {
			void** slot = &static_cast<void**>(allocator.data)[index];
			if (slot)
				*slot = a_item;
		}
		return index;
	}

	uint32_t IndexOf(void* const& a_item) const
	{
		uint32_t found = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && found == 0xFFFFFFFF; ++i) {
			if (static_cast<void**>(allocator.data)[i] == a_item)
				found = i;
		}
		return found;
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

uint32_t PointerArray::AddUnique_BGSTextureSet_BSTArrayHeapAllocator(void* const& arValue)
{
	uint32_t index = IndexOf(arValue);
	if (index == 0xFFFFFFFF)
		index = PushBack(arValue);
	return index;
}
}   // namespace ns_AddUnique_BGSTextureSet_BSTArrayHeapAllocator

// @f4 0x1406093f0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_TESRace {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESRace: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESRace(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_TESRace

// @f4 0x140609410  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESRace_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_TESRace_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_TESRace_BSIntToType

// @f4 0x1406094b0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_BGSCharacterMorph {
struct Item {
    uint8_t pad00[0x88];
    uint32_t id;
};

struct Ctx {
    uint32_t* targetId;
    bool* foundOut;
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Item** Data() const { return static_cast<Item**>(data); }

    Item** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Item*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Item** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Item*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(Ctx* ctx, bool fastRemove);
};

struct EndIter {
    Item** ptr;
    EndIter(const Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x1406094b0
void Array::ForEachRemovable(Ctx* aFunctor, bool abRemoveFast) {
    (void)aFunctor;
    Item** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter(this).ptr && result == 1) {
        bool removeItem = ((*it)->id == *aFunctor->targetId);
        *aFunctor->foundOut = removeItem;
        result = !(*aFunctor->foundOut);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_BGSCharacterMorph

// @f4 0x140609630  bscore/BSTScatterTable.h:606
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x140609870  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BGSCharacterMorph {
struct ChainTarget;

void BSFixedStringCS_ctor_2(void* dest, void* src);
void BSFixedString_ctor_2(ChainTarget*,void*);

struct Preset
{
    uint64_t Name;
    void* cMorph;
    void* pTextureSet;
    uint8_t cFlags;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
    uint32_t uiID;
};

struct Owner32
{
    Preset* entries;
};

void BSTArray_ConstructItems_BGSCharacterMorph(Owner32* owner, uint32_t aiStartIndex, uint32_t aiCount, Preset* aP0)
{
    Preset* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (entry != 0)
        {
            BSFixedStringCS_ctor_2(entry, aP0);
            BSFixedString_ctor_2((ChainTarget*)&entry->cMorph, (void*)&aP0->cMorph);
            entry->pTextureSet = aP0->pTextureSet;
            entry->cFlags = aP0->cFlags;
            entry->uiID = aP0->uiID;
        }
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BGSCharacterMorph

// @f4 0x1406098e0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_ConstructItems_BGSEquipSlot {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern uint8_t atexit_BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(void* str, const char* text);
void BSFixedString_ctor_2(void* str, const void* other);
void atexit_atonexit(void* object);

extern uint8_t BSFixedString_QEmptyString_empty[];

struct Slot16
{
    void* unk00;
    uint8_t name[8];
};

struct SlotArrayOwner
{
    Slot16* slots;
};

void BSTArray_EquipSlotData_BSTArrayHeapAllocator_ConstructItems_BGSEquipSlot(SlotArrayOwner* owner, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    Slot16* slot = &owner->slots[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (slot != 0)
        {
            uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
            if ((flags & 1) == 0)
            {
                BSFixedString_QEmptyString_local_static_guard = flags | 1;
                BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
                atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
            }
            slot->unk00 = aP0;
            BSFixedString_ctor_2(&slot->name, &BSFixedString_QEmptyString_empty);
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_ConstructItems_BGSEquipSlot

// @f4 0x140609970  bscore/BSTArray.inl:1352
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructItems_char_TESRace {
extern BSFixedString* BSFixedString_ctor_char(BSFixedString*, const char*);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140609970
void BSTArray<BSFixedString, BSTArrayHeapAllocator>::ConstructItems<const char*>(
    unsigned aiStartIndex, unsigned aiCount, const char* aP0)
{
    BSFixedString* next = static_cast<BSFixedString*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            BSFixedString_ctor_char(next, aP0);
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructItems_char_TESRace

// @f4 0x140609a30  bscore/bstarrayalg.h:197
namespace ns_Find_BGSCharacterMorph_Group_ArrayEqualFunctor_TESRace {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSCharacterMorph_Group_ArrayEqualFunctor_TESRace(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSCharacterMorph_Group_ArrayEqualFunctor_TESRace

// @f4 0x140609a80  bscore/bstarrayalg.h:197
namespace ns_Find_BGSCharacterMorph_Group_ArrayEqualFunctor_TESRace_2 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSCharacterMorph_Group_ArrayEqualFunctor_TESRace_2(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSCharacterMorph_Group_ArrayEqualFunctor_TESRace_2

// @f4 0x140609ad0  bscore/bstarrayalg.h:220
namespace ns_Find_BGSCharacterMorph_Group_BSTArray_TESRace {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSCharacterMorph_Group_BSTArray_TESRace(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSCharacterMorph_Group_BSTArray_TESRace

// @f4 0x140609b20  bscore/bstarrayalg.h:220
namespace ns_Find_BGSCharacterMorph_Group_BSTArray_TESRace_2 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSCharacterMorph_Group_BSTArray_TESRace_2(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSCharacterMorph_Group_BSTArray_TESRace_2

// @f4 0x140609b70  bscore/bstarrayalg.h:220
namespace ns_Find_BGSHeadPart_BSTArrayHeapAllocator_BGSHeadPart_TESRace {
struct SceneNode;

struct SceneNodeArray
{
    SceneNode** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find_BGSHeadPart_BSTArrayHeapAllocator_BGSHeadPart_TESRace(SceneNode* const& target) const;
};

uint32_t SceneNodeArray::Find_BGSHeadPart_BSTArrayHeapAllocator_BGSHeadPart_TESRace(SceneNode* const& arValue) const
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != uint32_t(-1))
            break;
        if (entries[index] == arValue)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BGSHeadPart_BSTArrayHeapAllocator_BGSHeadPart_TESRace

// @f4 0x140609bc0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSTextureSet_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSTextureSet_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSTextureSet_ArrayEqualFunctor

// @f4 0x140609c10  bscore/bstarrayalg.h:220
namespace ns_Find_BGSTextureSet_BSTArrayHeapAllocator_BGSTextureSet {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSTextureSet_BSTArrayHeapAllocator_BGSTextureSet(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSTextureSet_BSTArrayHeapAllocator_BGSTextureSet

// @f4 0x140609ca0  bscore/bstarrayalg.h:197
namespace ns_Find_EquipSlotData_TESRace {
// The equipment-slot array of a TESRace.  src: PDB 1.10.155
struct EquipSlotArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Find<EquipSlotData, ArrayEqualFunctor<EquipSlotData, BGSEquipSlot const*>,
//      BSTArrayHeapAllocator, BGSEquipSlot const*>  src: PDB 1.10.155
uint32_t Find_EquipSlotData_TESRace(
    const EquipSlotArray* arArray,
    void* const* arValue,
    uint32_t aiStartIndex)
{
    uint32_t iSize = arArray->size;
    uint32_t result = 0xFFFFFFFFu;
    if (aiStartIndex < iSize)
    {
        do
        {
            if (result != 0xFFFFFFFFu)
                break;
            if (*(void**)((const char*)arArray->data + (uint64_t)aiStartIndex * 16) == *arValue)
                result = aiStartIndex;
            ++aiStartIndex;
        } while (aiStartIndex < iSize);
    }
    return result;
}
}   // namespace ns_Find_EquipSlotData_TESRace

// @f4 0x140609cf0  bscore/bstarrayalg.h:220
namespace ns_Find_EquipSlotData_BSTArrayHeapAllocator_BGSEquipSlot_TESRace {
struct Entry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_EquipSlotData_BSTArrayHeapAllocator_BGSEquipSlot_TESRace(SearchArray* arArray, SearchValue* arValue)
{
    int found = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (arArray->entries[i].value == arValue->value)
            found = (int)i;
    }
    return found;
}
}   // namespace ns_Find_EquipSlotData_BSTArrayHeapAllocator_BGSEquipSlot_TESRace

// @f4 0x140609db0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_4936ae54 {
namespace BGSCharacterTint
{
    class Template
    {
    public:
        class Entry
        {
        public:
            uint64_t unknown00, unknown08, unknown10;
            uint32_t unknown18;
            uint16_t usID;
        };
    };
}

typedef BGSCharacterTint::Template::Entry Element;
enum ForEachResult { kStop, kContinue };

struct FindByIDVisitor
{
    const uint16_t& id;
    Element*& found;

    ForEachResult operator()(Element* apElement) const
    {
        if (apElement->usID == id)
            found = apElement;
        return found ? kStop : kContinue;
    }
};

struct ForwardingFunctor
{
    ForEachResult& result;
    const FindByIDVisitor& visitor;

    ForEachResult operator()(Element* const& apElement) const
    {
        result = visitor(apElement);
        return result;
    }
};

class TintTemplateEntryArray
{
public:
    class iterator
    {
    public:
        iterator(Element** apEntry) : entry(apEntry) {}
        Element*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        Element** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    ForEachResult BSTArray_ForEach_lambda_4936ae54(const ForwardingFunctor& functor) const;

    Element** data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

// src: PC_PDB_2019 0x140609db0 (BSTArray<BGSCharacterTint::Template::Entry*>::ForEach<lambda>; placeholder name)
ForEachResult TintTemplateEntryArray::BSTArray_ForEach_lambda_4936ae54(const ForwardingFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_4936ae54

// @f4 0x140609e30  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_51f05ed0 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data) + size); }
};

namespace BGSCharacterMorph
{
struct Preset
{
    BSFixedString kName;
    BSFixedString kMorphName;
    void* pTextureSet;
    uint8_t uiFlags;
    uint32_t uiID;
};

struct Group
{
    BSFixedString kName;
    BSTArray<Preset> kPresets;
};
}

// Finds the preset with the requested ID in a morph group.
struct FindPresetByIDFunctor
{
    BSContainer::ForEachResult operator()(BGSCharacterMorph::Group* apGroup) const
    {
        for (BSTArray<BGSCharacterMorph::Preset>::const_iterator it = apGroup->kPresets.begin(), last = apGroup->kPresets.end(); it != last; ++it)
        {
            if ((*it).uiID == auiID)
            {
                rpPreset = &*it;
                break;
            }
        }
        return rpPreset == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }

    const uint32_t& auiID;
    BGSCharacterMorph::Preset*& rpPreset;
};

class GroupArray : public BSTArray<BGSCharacterMorph::Group*>
{
public:
    BSContainer::ForEachResult BSTArray_ForEach_lambda_51f05ed0(const FindPresetByIDFunctor& arFunctor) const;
};

// src: PC_PDB_2019 0x140609e30
BSContainer::ForEachResult GroupArray::BSTArray_ForEach_lambda_51f05ed0(const FindPresetByIDFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), last = end(); it != last; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_51f05ed0

// @f4 0x140609ed0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_5363602d {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apElement) : pElement(apElement) {}

        T& operator*() const { return *pElement; }
        T* operator->() const { return pElement; }
        iterator& operator++()
        {
            ++pElement;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pElement != arOther.pElement; }

        T* pElement;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)this->data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)this->data + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

class BGSCharacterMorph
{
public:
    struct Morph
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t uiID;
    };

    class Group
    {
    public:
        uint64_t unk00;
        BSTArray<Morph, BSTArrayHeapAllocator> MorphArray;
    };
};

// Finds the morph group that holds the morph with a given ID.
struct FindMorphGroupFunctor
{
    BSContainer::ForEachResult operator()(BGSCharacterMorph::Group* apGroup) const
    {
        for (BSTArray<BGSCharacterMorph::Morph, BSTArrayHeapAllocator>::iterator it = apGroup->MorphArray.begin(), itEnd = apGroup->MorphArray.end(); it != itEnd; ++it)
        {
            if (it->uiID == *pMorphID)
            {
                *ppFoundGroup = apGroup;
                break;
            }
        }
        return (BSContainer::ForEachResult)(*ppFoundGroup == 0);
    }

    const uint32_t* pMorphID;
    BGSCharacterMorph::Group** ppFoundGroup;
};

// src: PC_PDB_2019 0x140609ff0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>::ForEach<FindMorphGroupFunctor>(const FindMorphGroupFunctor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_5363602d

// @f4 0x140609ff0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_a449e39f {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apElement) : pElement(apElement) {}

        T& operator*() const { return *pElement; }
        T* operator->() const { return pElement; }
        iterator& operator++()
        {
            ++pElement;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pElement != arOther.pElement; }

        T* pElement;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)this->data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)this->data + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

class BGSCharacterMorph
{
public:
    struct Morph
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t uiID;
    };

    class Group
    {
    public:
        uint64_t unk00;
        BSTArray<Morph, BSTArrayHeapAllocator> MorphArray;
    };
};

// Finds the morph group that holds the morph with a given ID.
struct FindMorphGroupFunctor
{
    BSContainer::ForEachResult operator()(BGSCharacterMorph::Group* apGroup) const
    {
        for (BSTArray<BGSCharacterMorph::Morph, BSTArrayHeapAllocator>::iterator it = apGroup->MorphArray.begin(), itEnd = apGroup->MorphArray.end(); it != itEnd; ++it)
        {
            if (it->uiID == *pMorphID)
            {
                *ppFoundGroup = apGroup;
                break;
            }
        }
        return (BSContainer::ForEachResult)(*ppFoundGroup == 0);
    }

    const uint32_t* pMorphID;
    BGSCharacterMorph::Group** ppFoundGroup;
};

// src: PC_PDB_2019 0x140609ff0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>::ForEach<FindMorphGroupFunctor>(const FindMorphGroupFunctor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_a449e39f

// @f4 0x14060a0a0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_d338042d {
struct Entry
{
    uint8_t unknown00[0x1c];
    uint16_t key;
};

struct CharacterTintGroup
{
    uint8_t unknown00[0x10];
    uint64_t entries;
    uint8_t unknown18[0x8];
    uint32_t entryCount;
};

struct CharacterTintGroupArray
{
    uint64_t entries;
    uint8_t unknown08[0x8];
    uint32_t entryCount;
};

struct CharacterTintQuery
{
    const uint16_t* key;
    Entry** found;
};

struct CharacterTintFunctor
{
    uint32_t* keepGoing;
    CharacterTintQuery* query;
};

struct CharacterTintGroupIterator
{
    CharacterTintGroup** current;
    CharacterTintGroupIterator(CharacterTintGroup** at) : current(at) {}
    bool operator!=(const CharacterTintGroupIterator& other) const { return current != other.current; }
    void operator++() { ++current; }
    CharacterTintGroup* operator*() const { return *current; }
};

struct CharacterTintEntryIterator
{
    Entry** current;
    CharacterTintEntryIterator(Entry** at) : current(at) {}
    bool operator!=(const CharacterTintEntryIterator& other) const { return current != other.current; }
    void operator++() { ++current; }
    Entry* operator*() const { return *current; }
};

// src: PC_PDB_2019 0x14060a0a0
uint32_t BSTArray_ForEach_lambda_d338042d(CharacterTintGroupArray* groups, CharacterTintFunctor* functor)
{
    CharacterTintGroupIterator it = CharacterTintGroupIterator(groups->entryCount == 0 ? 0 : reinterpret_cast<CharacterTintGroup**>(groups->entries));
    CharacterTintGroupIterator end = CharacterTintGroupIterator(groups->entryCount == 0 ? 0 : reinterpret_cast<CharacterTintGroup**>(groups->entries) + groups->entryCount);
    if (it != end) {
        uint32_t result;
        do {
            CharacterTintGroup* group = *it;
            uint32_t* keepGoing = functor->keepGoing;
            CharacterTintQuery* query = functor->query;
            CharacterTintEntryIterator entryIt = CharacterTintEntryIterator(group->entryCount == 0 ? 0 : reinterpret_cast<Entry**>(group->entries));
            CharacterTintEntryIterator entryEnd = CharacterTintEntryIterator(group->entryCount == 0 ? 0 : reinterpret_cast<Entry**>(group->entries) + group->entryCount);
            for (; entryIt != entryEnd; ++entryIt) {
                Entry* entry = *entryIt;
                if (entry->key == *query->key)
                    *query->found = entry;
                *keepGoing = *query->found == 0;
                if (*keepGoing != 1)
                    break;
            }
            result = *functor->keepGoing;
            if (result != 1)
                break;
            ++it;
        } while (it != end);
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_d338042d

// @f4 0x14060a170  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_dd857c46 {
struct Entry
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void method(void* target) = 0;
};

struct LambdaTarget
{
    void* value;
};

struct Lambda
{
    LambdaTarget* target;
};

struct EntryArray
{
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator
    {
        Entry** current;
        Iterator(Entry** at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        Entry* operator*() const { return *current; }
    };

    Iterator begin() { return Iterator(itemCount.size == 0 ? 0 : static_cast<Entry**>(items.data)); }
    Iterator end() { return Iterator(itemCount.size == 0 ? 0 : static_cast<Entry**>(items.data) + itemCount.size); }
};

// src: PC_PDB_2019 0x14060a170
int BSTArray_ForEach_lambda_dd857c46(EntryArray* array, Lambda const& functor)
{
    for (EntryArray::Iterator it = array->begin(), end = array->end(); it != end; ++it) {
        (*it)->method(functor.target->value);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_dd857c46

// @f4 0x14060a1d0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_df889c68 {
// addr: 0x14060a1d0
// src: public symbol PC_PDB_2019 0x14060a1d0
// BSTArray<BGSCharacterTint::Template::Group*,BSTArrayHeapAllocator>::ForEach<<lambda_df889c6879e79c6a09d8e88334df9ee7> >

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class T>
class BSTArrayIterator
{
public:
    T* p;
    BSTArrayIterator(T* ap) : p(ap) {}
    T& operator*() const { return *p; }
    BSTArrayIterator& operator++() { ++p; return *this; }
    bool operator!=(const BSTArrayIterator& o) const { return p != o.p; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class LocalBSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    bool empty() const { return size == 0; }
    iterator begin() const
    {
        if (empty())
            return iterator(0);
        return iterator(static_cast<T*>(data));
    }
    iterator end() const
    {
        if (empty())
            return iterator(0);
        return iterator(static_cast<T*>(data) + size);
    }
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        iterator it = begin();
        const iterator last = end();
        for (; it != last; ++it)
        {
            if (functor(*it) != BSContainer::kContinue)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

namespace BGSCharacterTint {
namespace Template {
    class Entry
    {
    public:
        virtual ~Entry();
        virtual void V1();
        virtual void InitItem(void* apForm);
    };
    class LocalGroup
    {
    public:
        char pad[0x10];
        LocalBSTArray<Entry*> Entries;
    };
}
}

struct InnerLambda
{
    void*** pppTarget;
    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Entry* apEntry) const
    {
        apEntry->InitItem(**pppTarget);
        return BSContainer::kContinue;
    }
};

struct Lambda
{
    void*** pppTarget;
    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::LocalGroup* apGroup) const
    {
        InnerLambda f = { pppTarget };
        apGroup->Entries.ForEach(f);
        return BSContainer::kContinue;
    }
};

struct GroupArray : public LocalBSTArray<BGSCharacterTint::Template::LocalGroup*>
{
    BSContainer::ForEachResult BSTArray_ForEach_lambda_df889c68(const Lambda& functor) const;
};

BSContainer::ForEachResult GroupArray::BSTArray_ForEach_lambda_df889c68(const Lambda& functor) const
{
    iterator it = begin();
    const iterator last = end();
    for (; it != last; ++it)
    {
        if (functor(*it) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_df889c68

// @f4 0x14060a280  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_e12c3a21 {
struct VisitorNode;
struct VisitContext
{
    void* firstArgument;
    void* secondArgument;
};

struct VisitorNodes
{
    VisitorNode** entries;
    uint64_t allocationState;
    uint32_t count;

    VisitorNode** GetIterator(uint32_t index, uint32_t entryCount) const
    {
        VisitorNode** result = 0;
        if (entryCount)
            result = entries + index;
        return result;
    }
};

int32_t BGSEquipSlot_ForEachBaseSlot_lambda_51077e0a_lambda_c06472bf(VisitorNode* node, void* firstArgument, void* secondArgument);

int32_t BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_e12c3a21(const VisitorNodes* nodes, const VisitContext* functor)
{
    uint32_t count = nodes->count;
    VisitorNode** current = nodes->GetIterator(0, count);
    VisitorNode** end = nodes->GetIterator(count, count);
    int32_t result = 1;
    for (; current != end; ++current)
    {
        int32_t status = BGSEquipSlot_ForEachBaseSlot_lambda_51077e0a_lambda_c06472bf(*current, functor->firstArgument, functor->secondArgument);
        result = status;
        if (status != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_e12c3a21

// @f4 0x14060a300  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_883289dd {
class ActorValueInfo
{
	public:
		uint8_t unk000[0x16c];   // 000
		uint32_t uiFlags;        // 16c
		uint32_t eType;          // 170
};

class BGSPropertySheet
{
	public:
		void SetPropertyValue( const ActorValueInfo& arInfo, float afValue );
};


class ActorValue : public BSTSingletonImplicit<ActorValue>
{
	public:
		enum AVType { AVTYPE_ALL = 0xa };


		ActorValueInfo* pInfoA[0x87];                              // 000
		BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> AllA;      // 438
};

class TESDataHandler
{
	public:
		uint8_t unk000[0x998];                                     // 000
		BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> AVInfoA;   // 998
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

class TESRace
{
	public:
		uint8_t unk000[0xa8];               // 000
		BGSPropertySheet PropertySheet;     // a8
};

// The lambda TESRace.cpp passes (<lambda_883289dd00b3acab3ed2c1ca5ae5eb98>): it captures the race.
struct ResetRacePropertyFunctor
{
	void operator()( ActorValueInfo* apInfo ) const { pRace->PropertySheet.SetPropertyValue( *apInfo, 0.0f ); }

	TESRace* pRace;   // 00
};

typedef BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> AVInfoArray;
inline ActorValueInfo** AVBegin( AVInfoArray& arArray ) { ActorValueInfo** p = 0; if ( arArray.size ) p = static_cast<ActorValueInfo**>( arArray.data ); return p; }
inline ActorValueInfo** AVEnd( AVInfoArray& arArray ) { ActorValueInfo** p = 0; if ( arArray.size ) p = static_cast<ActorValueInfo**>( arArray.data ) + arArray.size; return p; }

// src: PC_PDB_2019 0x14060a300
// Real name: ActorValue::ForEachActorValue<<lambda_883289dd00b3acab3ed2c1ca5ae5eb98> >, the lambda TESRace.cpp passes;
// a lambda's type cannot be named in source, so the instance is written out with the functor above.
void ActorValue_ForEachActorValue_lambda_883289dd( const ResetRacePropertyFunctor& arFunctor, ActorValue::AVType aeType )
{
	ActorValueInfo** pBegin;
	ActorValueInfo** pEnd;
	if ( aeType == 5 )
	{
		AVInfoArray& rArray = ActorValue::QInstance().AllA;
		pBegin = AVBegin( rArray );
		pEnd = AVEnd( rArray );
	}
	else
	{
		AVInfoArray& rArray = BSTSingletonSDMBase_pinstanceS_TESDataHandler->AVInfoA;
		pBegin = AVBegin( rArray );
		pEnd = AVEnd( rArray );
	}
	if ( aeType != 5 )
	{
		for ( ActorValueInfo** p = pBegin; p != pEnd; ++p )
		{
			ActorValueInfo* pInfo = *p;
			if ( pInfo && ( aeType == ActorValue::AVTYPE_ALL || pInfo->eType == aeType ) && ( (uint8_t)( pInfo->uiFlags >> 1 ) & 1 ) == 0 )
			{
				arFunctor( pInfo );
			}
		}
	}
	else
	{
		for ( ActorValueInfo** p = pBegin; p != pEnd; ++p )
		{
			if ( *p )
			{
				arFunctor( *p );
			}
		}
	}
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_883289dd

// @f4 0x14060a400  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_51077e0a_lambda_c06472bf {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_51077e0a_lambda_c06472bf(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_51077e0a_lambda_c06472bf(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_51077e0a_lambda_c06472bf

// @f4 0x14060a4e0  shared/tesforms/character/BGSCharacterTint.h:449
namespace ns_BGSCharacterTint_Template_Group_ForEachEntry_lambda_dd857c46 {
class TESForm;

class Source
{
public:
    TESForm** unknown000;
};

class TESForm
{
public:
    virtual void unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent(TESForm* other);
};

class Group
{
public:
    uint32_t BGSCharacterTint_Template_Group_ForEachEntry_lambda_dd857c46(Source* source);

    uint8_t unknown000[0x10];
    TESForm** EntriesA_pBuffer;
    uint8_t unknown018[0x8];
    uint32_t EntriesA_iSize;
};

uint32_t Group::BGSCharacterTint_Template_Group_ForEachEntry_lambda_dd857c46(Source* arFunctor)
{
    TESForm** begin = EntriesA_iSize == 0 ? 0 : EntriesA_pBuffer;
    TESForm** end = EntriesA_iSize == 0 ? 0 : EntriesA_pBuffer + EntriesA_iSize;
    for (TESForm** item = begin; item != end; ++item)
    {
        TESForm* element = *item;
        TESForm** target = arFunctor->unknown000;
        element->InitializeDataComponent(*target);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSCharacterTint_Template_Group_ForEachEntry_lambda_dd857c46

// @f4 0x14060a540  shared/tesforms/character/BGSCharacterTint.h:219
namespace ns_BGSCharacterTint_Template_Groups_ForEachEntry_lambda_dd857c46 {
// addr: 0x1402a9010
// src: reasoned name

extern "C" void BSTArray_ForEach_lambda_df889c68(void*, void*);

void BGSCharacterTint_Template_Groups_ForEachEntry_lambda_dd857c46(void* a, void* t)
{
    void* first = a;
    void* value = t;
    BSTArray_ForEach_lambda_df889c68(first, &value);
}
}   // namespace ns_BGSCharacterTint_Template_Groups_ForEachEntry_lambda_dd857c46

// @f4 0x14060a5c0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_2bb257a6 {
// One item in a group.  src: reasoned name
struct GroupItem
{
    char pad0[0x16C];
    unsigned int m_uiFlags16C;  // +0x16C
    unsigned int m_iField170;   // +0x170
};

// One group of items.  src: reasoned name
struct ItemGroup
{
    GroupItem** m_pItems;     // +0x00
    char pad8[0x10 - 0x08];
    unsigned int m_uiCount;   // +0x10
};

// The object holding the groups.  src: reasoned name
struct TESDataHandler
{
    char pad0[0x68];
    ItemGroup m_groups[1];    // +0x68
};

// The arguments of the update.  src: reasoned name
struct UpdateArgs
{
    int* m_pId;       // +0x00
    void** m_pOwner;  // +0x08
};

// Applies the value to one item.  src: reasoned name
extern "C" void BGSPropertySheet_SetPropertyValue(void* aTarget, GroupItem* aItem, float aValue);

// Applies the value to every matching item of the group.
// src: reasoned name
void TESDataHandler_ForEachFormOfType_lambda_2bb257a6(TESDataHandler* self, int aeType, UpdateArgs* arFunc)
{
    ItemGroup& group = self->m_groups[aeType];
    GroupItem** end = NULL;
    GroupItem** it = NULL;
    if (group.m_uiCount)
        it = group.m_pItems;
    if (group.m_uiCount)
        end = group.m_pItems + group.m_uiCount;

    for (; it != end; ++it)
    {
        GroupItem* item = *it;
        if (item == NULL)
            continue;
        int id = *arFunc->m_pId;
        if (id != 10 && item->m_iField170 != id)
            continue;
        unsigned char flagged = (unsigned char)(item->m_uiFlags16C >> 1);
        if ((flagged & 1) != 0)
            continue;
        BGSPropertySheet_SetPropertyValue((char*)*arFunc->m_pOwner + 0xa8, item, 0.0f);
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_2bb257a6

// @f4 0x14060a700  shared/tesforms/character/BGSBodyPartData.h:75
namespace ns_BGSBodyPartData_ForEachPart_lambda_d1f4dbee {
struct SlotUpdate {
    uint32_t type;
    void* data;
};

struct SlotEntry {
    char header[0x140];
    void* primary;
    void* secondary;
};

struct SlotOwner {
    char header[0x58];
    SlotEntry* slots[26];
};

void BGSTextureSet_QueueTextureSet(void* target, uint32_t type, void* data, void* extra);

// src: reasoned name (forwards an update to both targets of every slot)
void ForwardUpdateToAllSlots(SlotOwner* owner, SlotUpdate* arFunctor)
{
    for (int i = 0; i < 26; ++i) {
        SlotEntry* entry = owner->slots[i];
        if (entry) {
            if (entry->primary)
                BGSTextureSet_QueueTextureSet(entry->primary, arFunctor->type, arFunctor->data, 0);
            if (entry->secondary)
                BGSTextureSet_QueueTextureSet(entry->secondary, arFunctor->type, arFunctor->data, 0);
        }
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_d1f4dbee

// @f4 0x14060a7b0  shared/tesforms/character/TESRace.h:909
namespace ns_TESRace_ForEachTintGroupEntry_lambda_19096be8 {
struct TintContext {
    uint32_t* buffer;
    uint64_t value;
};

extern uint64_t BSTArray_ForEach_lambda_d338042d(uint64_t, TintContext*);

uint64_t TESRace_ForEachTintGroupEntry_lambda_19096be8(int64_t self, uint64_t t, int aeSex)
{
    uint32_t eres;
    TintContext context;

    context.value = t;
    context.buffer = &eres;

    int64_t* group = *(int64_t**)(self + 0x698 + (int64_t)aeSex * 8);
    if (!group || !*group)
        return BSContainer::Continue;

    return BSTArray_ForEach_lambda_d338042d((uint64_t)*group, &context);
}
}   // namespace ns_TESRace_ForEachTintGroupEntry_lambda_19096be8

// @f4 0x14060a800  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESRace {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_TESRace(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_TESRace(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESRace

// @f4 0x14060a870  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Slider_TESRace {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Slider_TESRace(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Slider_TESRace

// @f4 0x14060a8e0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESRace_IDLE_CHATTER_VALUE_TESRace {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESRace_IDLE_CHATTER_VALUE_TESRace(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESRace_IDLE_CHATTER_VALUE_TESRace(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESRace_IDLE_CHATTER_VALUE_TESRace

// @f4 0x14060a970  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_RACE_DATA {
// A scratch-heap buffer with a write cursor.
struct ScrapBuffer {
    void* data;
    uint32_t size;
    void* cursor;
    uint16_t count;
};

struct TESFile {
    uint8_t unk000[0x2b0];
    uint16_t count;
    uint8_t unk2B2[0x6];
    uint32_t m_actualChunkSize;
    bool GetChunkDataStructStream(Output* output);
};


void BSStreamer_ScrapAllocator_Allocate(ScrapBuffer* buffer);
void BSStreamer_ScrapAllocator_Free(ScrapBuffer* buffer);
bool TESFile_GetChunkData_uint(TESFile* object, void* data, uint32_t size);
void RACE_DATA_LoadFrom(Output* output, ScrapBuffer* buffer);

// Writes the object into a scratch buffer and, if that worked, hands the buffer to the output.
bool TESFile::GetChunkDataStructStream(Output* aStruct)
{
    ScrapBuffer buffer;
    buffer.size = m_actualChunkSize;
    BSStreamer_ScrapAllocator_Allocate(&buffer);
    buffer.cursor = buffer.data;
    buffer.count = count;
    bool written = TESFile_GetChunkData_uint(this, buffer.data, buffer.size);
    if (written)
        RACE_DATA_LoadFrom(aStruct, &buffer);
    BSStreamer_ScrapAllocator_Free(&buffer);
    return written;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_RACE_DATA

// @f4 0x14060aa80  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_BGSDebris_TESForm_DefaultFormIDResolver_BGSDebris {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSDebris : public TESForm
{
public:
    virtual ~BGSDebris();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_BGSDebris_TESForm_DefaultFormIDResolver_BGSDebris(BGSDebris** apData, unsigned int& auiID, TESForm* apOwner)
{
    auiID = *reinterpret_cast<unsigned int*>(apData);
    if (auiID && apOwner) {
        TESForm::AddCompileIndex(auiID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(auiID);
        *apData = dynamic_cast<BGSDebris*>(pForm);
        return *apData ? true : false;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_BGSDebris_TESForm_DefaultFormIDResolver_BGSDebris

// @f4 0x14060ab00  shared/formcomponents/TESForm.h:1165
class TESFile;



TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_BGSMovementType(BGSMovementType** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<BGSMovementType*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}

// @f4 0x14060ab80  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_TESRace_TESForm_DefaultFormIDResolver_TESRace {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class TESRace : public TESForm
{
public:
    virtual ~TESRace();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_TESRace_TESForm_DefaultFormIDResolver_TESRace(TESRace** apData, unsigned int& auiID, TESForm* apOwner)
{
    auiID = *reinterpret_cast<unsigned int*>(apData);
    if (auiID && apOwner) {
        TESForm::AddCompileIndex(auiID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(auiID);
        *apData = dynamic_cast<TESRace*>(pForm);
        return *apData ? true : false;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_TESRace_TESForm_DefaultFormIDResolver_TESRace

// @f4 0x14060ac00  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_Slider {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_Slider(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Slider

// @f4 0x14060acc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESRace {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESRace(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESRace

// @f4 0x14060ad80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BGSCharacterMorph_BONE_MODIFIER_MIN_MAX {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_BGSCharacterMorph_BONE_MODIFIER_MIN_MAX(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BGSCharacterMorph_BONE_MODIFIER_MIN_MAX

// @f4 0x14060ae40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BGSCharacterMorph_BoneBaseScales {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_BGSCharacterMorph_BoneBaseScales(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BGSCharacterMorph_BoneBaseScales

// @f4 0x14060af00  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TransformMinMax {
// One slot in the tracked-handle array.  The link field keeps the owner of the
// handle alive until the slot is released.  // src: reasoned name from the handle-release pattern
struct TrackedHandleSlot {
    void* handle;          // +0x00
    uint64_t reserved;     // +0x08
    void* link;            // +0x10
};

// Owner of the tracked-handle array.  // src: reasoned name from the field layout
struct TrackedHandleList {
    uint32_t unused0;      // +0x00
    uint32_t count;        // +0x04
    uint32_t mark8;        // +0x08
    uint32_t markC;        // +0x0c
    uint64_t unused10;     // +0x10
    uint64_t unused18;     // +0x18
    TrackedHandleSlot* slots; // +0x20
};

extern "C" {
void BSFixedString_dtor(TrackedHandleSlot* slot);
void MemoryManager_Deallocate(void* manager, void* list, int flags);
void MemoryManager_UpdateInitState(void* manager, void* state);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
}

// Releases every live slot, optionally tearing the array down entirely.
// src: reasoned name from the slot-release and teardown behaviour
void BSTScatterTableBase_KillTable_TransformMinMax(TrackedHandleList* self, void (*aFunctor)(TrackedHandleSlot*, void*), bool abFreeMemory)
{
    TrackedHandleSlot* slot = self->slots;
    if (slot) {
        uint32_t remaining = self->count;
        while (remaining--) {
            if (slot->link) {
                aFunctor(slot, &slot->reserved);
                slot->link = nullptr;
                BSFixedString_dtor(slot);
            }
            ++slot;
        }
        if (abFreeMemory) {
            TrackedHandleSlot* const slots = self->slots;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, slots, 0);
            self->count = 0;
            self->slots = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t finalCount = self->count;
    self->mark8 = finalCount;
    self->markC = finalCount;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TransformMinMax

// @f4 0x14060afc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSCharacterMorph_BONE_MODIFIER_MIN_MAX_BSContainer {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* data;
};

struct Node {
    uint64_t unk00;
    void* ptr08;
    void* ptr10;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_BGSCharacterMorph_BONE_MODIFIER_MIN_MAX_BSContainer(Cls* self, uint32_t aFunctor, uint8_t abFreeMemory)
{
    Node* node = static_cast<Node*>(self->data);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->ptr10 != nullptr) {
                    void* p = node->ptr08;
                    if (MemoryManager_Instance_uiinitFence != 2U) {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
                    node->ptr10 = nullptr;
                    BSFixedString_dtor(node);
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x18);
            } while (count != 0);
        }
        if (abFreeMemory != 0) {
            void* p = self->data;
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
            self->count = 0;
            self->data = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t c = self->count;
    self->unk08 = c;
    self->unk0c = c;
    return c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSCharacterMorph_BONE_MODIFIER_MIN_MAX_BSContainer

// @f4 0x14060b0b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSCharacterMorph_BoneBaseScales_BSContainer {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* data;
};

struct Node {
    uint64_t unk00;
    void* ptr08;
    void* ptr10;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_BGSCharacterMorph_BoneBaseScales_BSContainer(Cls* self, uint32_t aFunctor, uint8_t abFreeMemory)
{
    Node* node = static_cast<Node*>(self->data);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->ptr10 != nullptr) {
                    void* p = node->ptr08;
                    if (MemoryManager_Instance_uiinitFence != 2U) {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
                    node->ptr10 = nullptr;
                    BSFixedString_dtor(node);
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x18);
            } while (count != 0);
        }
        if (abFreeMemory != 0) {
            void* p = self->data;
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
            self->count = 0;
            self->data = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t c = self->count;
    self->unk08 = c;
    self->unk0c = c;
    return c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSCharacterMorph_BoneBaseScales_BSContainer

// @f4 0x14060b1a0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterMorph_Slider_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_Slider(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Slider_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Slider(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterMorph_Slider_NoOpPreviousValueFunctor

// @f4 0x14060b310  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESRace(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESRace(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor

// @f4 0x14060b480  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESRace {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BONE_MODIFIER_MIN_MAX(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BONE_MODIFIER_MIN_MAX(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_TESRace(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_TESRace(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BONE_MODIFIER_MIN_MAX(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BONE_MODIFIER_MIN_MAX(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BONE_MODIFIER_MIN_MAX(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESRace

// @f4 0x14060b5f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_BoneBaseScales_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BoneBaseScales(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BoneBaseScales(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_BoneBaseScales_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_BoneBaseScales_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BoneBaseScales(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BoneBaseScales(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BoneBaseScales(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_BoneBaseScales_NoOpPreviousValueFunctor

// @f4 0x14060b760  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Slider_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Slider_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_Slider(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_Slider(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSCharacterMorph_Slider_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_Slider(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Slider_BSTScatterTableKernel

// @f4 0x14060b7f0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESRace_IDLE_CHATTER_VALUE_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_TESRace(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESRace_IDLE_CHATTER_VALUE_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESRace(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESRace_IDLE_CHATTER_VALUE_BSTScatterTableKernel

// @f4 0x14060b880  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESRace {
void BSTScatterTableBase_Rehash_BONE_MODIFIER_MIN_MAX(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESRace(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BONE_MODIFIER_MIN_MAX(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESRace(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BONE_MODIFIER_MIN_MAX(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESRace

// @f4 0x14060b910  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSCharacterMorph_BoneBaseScales_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BoneBaseScales(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_BoneBaseScales_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_BGSCharacterMorph_BoneBaseScales_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_BoneBaseScales_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BoneBaseScales(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSCharacterMorph_BoneBaseScales_BSTScatterTableKernel

// @f4 0x14060b9b0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BGSKeyword_ctor_TESRace {
class BGSKeyword;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSKeyword*>: a BSTArray<BGSKeyword*, BSScrapArrayAllocator>.
class BGSKeywordPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSKeywordPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSKeywordPtrScrapArray* BGSKeywordPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(BGSKeyword*));
    return this;
}
}   // namespace ns_BSScrapArray_BGSKeyword_ctor_TESRace

// @f4 0x14060ba20  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_IKeywordFormBase_ctor_TESRace {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_IKeywordFormBase_ctor_TESRace();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_IKeywordFormBase_ctor_TESRace()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_IKeywordFormBase_ctor_TESRace

// @f4 0x14060ba50  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_InteractionUtils_InteractionCombatData_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_InteractionUtils_InteractionCombatData_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_InteractionUtils_InteractionCombatData_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_InteractionUtils_InteractionCombatData_ctor

// @f4 0x14060ba80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_ctor_TESRace {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_ctor_TESRace(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_ctor_TESRace

// @f4 0x14060baa0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSColorForm_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_ctor

// @f4 0x14060bac0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_TESRace {
class ScrapHeap;

// src: PDB 1.10.155
struct BSTArrayAllocatorFunctor_BSScrapArrayAllocator
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void BSTArrayBase_InitialReserve(BSTArrayBase* apBase, BSTArrayAllocatorFunctor_BSScrapArrayAllocator* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

// BSTArray<BGSKeyword *,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BSTArray_BGSKeyword_BSScrapArrayAllocator
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BGSKeyword *,BSScrapArrayAllocator>::BSTArray<BGSKeyword *,BSScrapArrayAllocator>  // src: PDB 1.10.155
BSTArray_BGSKeyword_BSScrapArrayAllocator* BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_TESRace(BSTArray_BGSKeyword_BSScrapArrayAllocator* this_, unsigned int aiReserveSize)
{
    this_->allocator.heap = nullptr;
    this_->allocator.data = nullptr;
    this_->allocator.capacity = 0;
    BSTArrayBase_ctor(&this_->base);
    BSTArrayAllocatorFunctor_BSScrapArrayAllocator arFunctor;
    arFunctor.__vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    arFunctor.pAllocator = &this_->allocator;
    BSTArrayBase_InitialReserve(&this_->base, &arFunctor, aiReserveSize, 8);
    return this_;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_TESRace

// @f4 0x14060bb30  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSTextureSet_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_ctor

// @f4 0x14060bb50  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSCharacterMorph_FacialBoneRegion_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSCharacterMorph_FacialBoneRegion_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSCharacterMorph_FacialBoneRegion_BSTArrayHeapAllocator_ctor

// @f4 0x14060bb70  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_ctor_TESRace {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_ctor_TESRace(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_ctor_TESRace

// @f4 0x14060bb90  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESNPC_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_ctor

// @f4 0x14060bbb0  bscore/BSTArray.inl:43
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_ctor_TESRace {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_IKeywordFormBase_BSScrapArrayAllocator_ctor_TESRace();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_IKeywordFormBase_BSScrapArrayAllocator_ctor_TESRace()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_ctor_TESRace

// @f4 0x14060bbe0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_AnimationStanceNodeLocationData_NiPoint3 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_AnimationStanceNodeLocationData_NiPoint3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_AnimationStanceNodeLocationData_NiPoint3

// @f4 0x14060bc00  bscore/BSTArray.inl:43
namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_EquipSlotData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_ctor

// @f4 0x14060bc20  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_InteractionUtils {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_InteractionUtils();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_InteractionUtils()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_InteractionUtils

// @f4 0x14060bc50  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESRace_MOVEMENT_SPEED_OVERRIDE_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESRace_MOVEMENT_SPEED_OVERRIDE_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESRace_MOVEMENT_SPEED_OVERRIDE_BSTArrayHeapAllocator_ctor

// @f4 0x14060bc70  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_ctor_TESRace {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_ctor_TESRace(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_ctor_TESRace

// @f4 0x14060c050  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BONE_MODIFIER_MIN_MAX {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BONE_MODIFIER_MIN_MAX(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BONE_MODIFIER_MIN_MAX

// @f4 0x14060c080  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BoneBaseScales {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BoneBaseScales(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BoneBaseScales

// @f4 0x14060c0f0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BONE_MODIFIER_MIN_MAX {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BONE_MODIFIER_MIN_MAX(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BONE_MODIFIER_MIN_MAX(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BONE_MODIFIER_MIN_MAX

// @f4 0x14060c130  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BoneBaseScales {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BoneBaseScales(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BoneBaseScales(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BoneBaseScales

// @f4 0x14060c270  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESRace_17_ctor {
class TESRace;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESRace, 17>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(17, this);
}
}   // namespace ns_ConcreteFormFactory_TESRace_17_ctor

// @f4 0x14060c320  bsanimation/BShkbHkxDB.h:143
namespace ns_BShkbHkxDB_DBTraits_ArgsType_ctor_bool {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BShkbHkxDB_DBTraits_ArgsType_ctor_bool(uint64_t self, uint64_t apLoadedToken, uint64_t arDBDataType)
{
    *reinterpret_cast<uint64_t*>(self) = apLoadedToken;
    BSFixedString_ctor_2((self + 8), arDBDataType);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    if (value3 == 0) {
        return self;
    }
    *reinterpret_cast<uint8_t*>(value3) = 0;
    return self;
}
}   // namespace ns_BShkbHkxDB_DBTraits_ArgsType_ctor_bool

// @f4 0x14060c350
namespace ns_BGSBehaviorGraphModel_ctor {
extern char BGSBehaviorGraphModel_vftable;

void TESModel_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* BGSBehaviorGraphModel_ctor(VtableObject* object)
{
    TESModel_ctor(object);
    object->vtable = &BGSBehaviorGraphModel_vftable;
    return object;
}
}   // namespace ns_BGSBehaviorGraphModel_ctor

// @f4 0x14060c380
namespace ns_BGSTextureModel_ctor {
extern char BGSTextureModel_vftable;

void TESModel_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* BGSTextureModel_ctor(VtableObject* object)
{
    TESModel_ctor(object);
    object->vtable = &BGSTextureModel_vftable;
    return object;
}
}   // namespace ns_BGSTextureModel_ctor

// @f4 0x14060c420  shared/tesforms/character/TESRace.h:349
namespace ns_EquipSlotData_ctor {
class BGSEquipSlot;
struct EquipSlotData;
void BSFixedString_ctor_2(void*, void*);

void* EquipSlotData_ctor(void* apArg1, void* apEquipSlot, void* arEquipSlotNode)
{
    *reinterpret_cast<void**>(apArg1) = apEquipSlot;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apEquipSlot = arEquipSlotNode;
    BSFixedString_ctor_2(apArg1, apEquipSlot);
    return temp;
}
}   // namespace ns_EquipSlotData_ctor

// @f4 0x14060c450  shared/tesforms/character/TESRace.h:1134
namespace ns_TESRace_FaceRelatedData_ctor {
struct FaceRelatedData;

struct BSFixedString
{
	char data[0x8];
};

struct FaceRelatedData
{
	unsigned __int64 pTintingTemplate;
	unsigned __int64 pFaceDetailsTextureSetsA;
	unsigned __int64 pDefaultFaceDetailsTextureSet;
	unsigned __int64 pPresetNPCsA;
	unsigned __int64 pAvailableHairColorsA;
	unsigned __int64 pDefaultHairColor;
	unsigned __int64 pHeadPartsA;
	unsigned __int64 pMorphGroupsA;
	unsigned __int64 pFacialBoneRegionsA;
	unsigned __int64 pNeckFatFacialBoneRegion;
	float kNeckFatAdjustmentScales_x;
	float kNeckFatAdjustmentScales_y;
	float kNeckFatAdjustmentScales_z;
	char pad5c[0x4];
	BSFixedString WrinkleMapPath;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void BSFixedString_ctor(void*, float);

FaceRelatedData* TESRace_FaceRelatedData_ctor(FaceRelatedData* apThis)
{
	apThis->pTintingTemplate = 0;
	apThis->pFaceDetailsTextureSetsA = 0;
	apThis->pDefaultFaceDetailsTextureSet = 0;
	apThis->pPresetNPCsA = 0;
	apThis->pAvailableHairColorsA = 0;
	apThis->pDefaultHairColor = 0;
	apThis->pHeadPartsA = 0;
	apThis->pMorphGroupsA = 0;
	apThis->pFacialBoneRegionsA = 0;
	apThis->pNeckFatFacialBoneRegion = 0;
	apThis->kNeckFatAdjustmentScales_x = NiPoint3_ZERO;
	float v0 = NiPoint3_ZERO_y;
	apThis->kNeckFatAdjustmentScales_y = v0;
	float v1 = NiPoint3_ZERO_z;
	apThis->kNeckFatAdjustmentScales_z = v1;
	BSFixedString_ctor(&apThis->WrinkleMapPath, v0);
	return apThis;
}
}   // namespace ns_TESRace_FaceRelatedData_ctor

// @f4 0x14060c4c0  shared/tesforms/character/BGSCharacterMorph.h:186
namespace ns_BGSCharacterMorph_FacialBoneRegion_ctor {
// The transform the regions default to and the empty scatter-table sentinel, as the executable names them.
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned char BSTScatterTableKernel_deadbeef_TransformMinMax[];

// The engine constructors this one calls, by the placeholders the symbol map resolves.
extern "C" void BGSLocalizedString_ctor(void* string);                       // BGSLocalizedString::BGSLocalizedString
extern "C" void BSFixedString_ctor(void* string);                       // BSFixedString::BSFixedString
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase

namespace BGSCharacterTint {
    // BGSCharacterTint::EntrySlot
    enum EntrySlot {
        kEntrySlot_Invalid = 0x1a
    };
}

namespace BGSHeadPart {
    // BGSHeadPart::HeadPartType
    enum HeadPartType {
        kHeadPartType_Invalid = 0xa
    };
}

// The engine's interned string handle (PC_PDB_2019: 8 bytes).
class BSFixedString {
public:
    BSFixedString()
    {
        BSFixedString_ctor(this);
    }

    void* pData;              // 0x0
};


namespace BGSCharacterMorph {

// A bone region's default transform: three rows of the region's default axes and its scale.
class Transform {
public:
    Transform()
    {
        fRotation[0] = NiPoint3_ZERO;
        fRotation[1] = NiPoint3_ZERO_y;
        fRotation[2] = NiPoint3_ZERO_z;
        fRotation[3] = NiPoint3_ZERO;
        fRotation[4] = NiPoint3_ZERO_y;
        fRotation[5] = NiPoint3_ZERO_z;
        fRotation[6] = NiPoint3_ZERO;
        fRotation[7] = NiPoint3_ZERO_y;
        fRotation[8] = NiPoint3_ZERO_z;
    }

    float fRotation[9];       // 0x00
    float fScale;             // 0x24
};

// A bone's morph range table in the state a fresh region starts in: no entries, no free slots, no
// sentinel chain, and the engine's empty sentinel entry.
class BoneMinMaxMap {
public:
    BoneMinMaxMap()
        : pEmpty(BSTScatterTableKernel_deadbeef_TransformMinMax)
        , uiCapacity(0)
        , uiScatterHash(0)
        , uiFreeCount(0)
        , pSentinel(0)
    {
    }

    void* pEntries;           // 0x00
    uint32_t uiSize;          // 0x08
    uint32_t uiCapacity;      // 0x0c
    uint32_t uiScatterHash;   // 0x10
    uint32_t uiFreeCount;     // 0x14
    const void* pEmpty;       // 0x18
    void* pTable;             // 0x20
    void* pSentinel;          // 0x28
};

// BSTArray<unsigned int, BSTArrayHeapAllocator>: an empty heap block and an empty element count.
class MorphSlidersArray {
public:
    MorphSlidersArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

// A bone region of the character morph system: the transform its bones default to, its two names, the
// tint slot and head part it is attached to, its bone ranges, the morph sliders it drives and its ID.
class FacialBoneRegion {
public:
    FacialBoneRegion(unsigned int auiID);

    Transform DefaultTransform;                          // 0x00
    BGSLocalizedString Name;                             // 0x28
    BSFixedString cAssociatedMorphGroupName;             // 0x30
    BGSCharacterTint::EntrySlot AssociatedTintSlot;      // 0x38
    BGSHeadPart::HeadPartType eAssociatedHeadPartType;   // 0x3c
    BoneMinMaxMap BoneMinMaxMap;                         // 0x40
    MorphSlidersArray AssociatedMorphSlidersA;           // 0x70
    const uint32_t uiID;                                 // 0x88
};

// src: PC_PDB_2019 0x14060c4c0
FacialBoneRegion::FacialBoneRegion(unsigned int auiID)
    : AssociatedTintSlot(BGSCharacterTint::kEntrySlot_Invalid)
    , eAssociatedHeadPartType(BGSHeadPart::kHeadPartType_Invalid)
    , uiID(auiID)
{
}

}
}   // namespace ns_BGSCharacterMorph_FacialBoneRegion_ctor

// @f4 0x14060c5b0  shared/tesforms/character/BGSCharacterMorph.h:107
namespace ns_BGSCharacterMorph_Group_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

void BSFixedString_ctor(BSFixedString* self) throw();

struct FixedStringDefault : BSFixedString
{
    FixedStringDefault() throw() { BSFixedString_ctor(this); }
};

struct Record
{
    Record() throw();

    FixedStringDefault name;      // 0x00
    LocalBSTArray<void*> first;        // 0x08
    LocalBSTArray<void*> second;       // 0x20
    uint16_t id;                            // 0x38
};

Record::Record() throw()
{
    id = 0xffff;
}
}   // namespace ns_BGSCharacterMorph_Group_ctor

// @f4 0x14060c600  shared/tesforms/character/BGSCharacterTint.h:189
namespace ns_BGSCharacterTint_Template_Groups_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Groups { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Groups* BGSCharacterTint_Template_Groups_ctor(Groups* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BGSCharacterTint_Template_Groups_ctor

// @f4 0x14060c630  shared/tesforms/character/TESRace.cpp:411
namespace ns_LoadedSubGraphData_ctor {
struct LoadedSubGraphData;
struct Object2;
struct Object3;

struct LoadedSubGraphData
{
    void* ActorKeywordA_pScrapHeap;
    void* ActorKeywordA_pBuffer;
    int ActorKeywordA_uiAllocSize;
    uint8_t pad14[0x4];
    unsigned char m18;
    uint8_t pad19[0x7];
    uint8_t pad21[0x1f];
    unsigned char m20;
    unsigned char m40;
    uint8_t pad41[0x7];
    unsigned char m48;
    uint8_t pad49[0x7];
    unsigned char m50;
    uint8_t pad51[0x7];
    void* AnimationPathsA_ppTail;
    void* AnimationPathsA_pCurr;
    void* AnimationPathsA_pAvail;
    void* AnimationPathsA_pCurrAddPos;
    void* AnimationPathsA_pCurrHeadPos;
    int AnimationPathsA_Size;
    void* LoadedSubGraphData_ctor();
};

struct Object2
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object3
{
    void* m0;
};

struct StackObj20
{
    void* __restrict m0;
    void* m8;
};

extern int uiMaxExpectedKeywordSC;
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void LoadedSubGraphData_Clear(void*);
void BSTArrayBase_ctor(void*) throw();
void BSTArrayBase_InitialReserve(void*, void*, int, int32_t);
void BSTObjectArenaScrapAllocBase_ctor(void*);
void BSFixedString_ctor(void*);

void* LoadedSubGraphData::LoadedSubGraphData_ctor()
{
    StackObj20 tmp;
    uint32_t value = uiMaxExpectedKeywordSC;
    void* zero = 0;
    this->ActorKeywordA_pScrapHeap = zero;
    this->ActorKeywordA_pBuffer = zero;
    this->ActorKeywordA_uiAllocSize = 0;
    BSTArrayBase_ctor((uint8_t*)this + 0x18);
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    tmp.m8 = this;
    auto t1 = (uint8_t*)this;
    BSTArrayBase_InitialReserve(t1 + 0x18, &tmp, value, 8);
    int value2 = uiMaxExpectedKeywordSC;
    Object2* sub;
    sub = (Object2*)(0x20 + (uint8_t*)this);
    sub->m0 = zero;
    sub->m8 = zero;
    sub->m10 = 0;
    BSTArrayBase_ctor((uint8_t*)sub + 0x18);
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    tmp.m8 = sub;
    auto t3 = (uint8_t*)sub;
    BSTArrayBase_InitialReserve(t3 + 0x18, &tmp, value2, 8);
    auto t4 = (uint8_t*)this;
    BSFixedString_ctor((t4) + 0x40);
    auto t2 = (uint8_t*)this;
    BSTObjectArenaScrapAllocBase_ctor(t2 + 0x48);
    Object3* __restrict sub2 = (Object3*)(0x50 + (uint8_t*)this);
    void* rcxValue = this;
    this->AnimationPathsA_pCurr = zero;
    this->AnimationPathsA_pAvail = zero;
    this->AnimationPathsA_pCurrAddPos = zero;
    sub2->m0 = zero;
    this->AnimationPathsA_ppTail = sub2;
    this->AnimationPathsA_pCurrHeadPos = zero;
    this->AnimationPathsA_Size = 0;
    LoadedSubGraphData_Clear(rcxValue);
    return this;
}
}   // namespace ns_LoadedSubGraphData_ctor

// @f4 0x14060c790  shared/tesforms/character/TESRace.h:1074
namespace ns_TESRace_MOVEMENT_SPEED_OVERRIDE_ctor {
extern "C" void* memset_2(void* dest, int value, size_t count);

struct MOVEMENT_SPEED_OVERRIDE {
    uint64_t pMoveType;
    uint8_t unk08[0x70];
};

extern "C" MOVEMENT_SPEED_OVERRIDE* TESRace_MOVEMENT_SPEED_OVERRIDE_ctor(MOVEMENT_SPEED_OVERRIDE* self)
{
    self->pMoveType = 0;
    uint32_t* p = reinterpret_cast<uint32_t*>(self->unk08);
    for (int i = 0; i < 0x1C; ++i) {
        p[i] = 0;
    }
    memset_2(self->unk08, 0, 0x70);
    return self;
}
}   // namespace ns_TESRace_MOVEMENT_SPEED_OVERRIDE_ctor

// @f4 0x14060c820
namespace ns_BGSCharacterMorph_Preset_ctor_TESRace {
extern "C" void BSFixedStringCS_ctor_2(void* self, void* other);
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct Preset {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint16_t unk1a;
    uint32_t unk1c;
};

extern "C" Preset* BGSCharacterMorph_Preset_ctor_TESRace(Preset* self, Preset* other)
{
    BSFixedStringCS_ctor_2(self, other);
    BSFixedString_ctor_2(&self->unk08, &other->unk08);
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    self->unk1c = other->unk1c;
    return self;
}
}   // namespace ns_BGSCharacterMorph_Preset_ctor_TESRace

// @f4 0x14060c870  shared/tesforms/character/BGSCharacterMorph.h:62
namespace ns_BGSCharacterMorph_Preset_ctor_uint {
struct Preset;

struct Preset
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u10;
	unsigned char u18;
	char pad19[0x3];
	unsigned int u1c;
};

void BGSLocalizedString_ctor();
void BSFixedString_ctor(void*);

Preset* BGSCharacterMorph_Preset_ctor_uint(Preset* apThis, unsigned int auiID)
{
	BGSLocalizedString_ctor();
	BSFixedString_ctor(&apThis->k8);
	apThis->u1c = (unsigned int)auiID;
	apThis->u10 = 0;
	apThis->u18 = 1;
	return apThis;
}
}   // namespace ns_BGSCharacterMorph_Preset_ctor_uint

// @f4 0x14060c8c0  shared/tesforms/character/BGSCharacterMorph.h:84
namespace ns_BGSCharacterMorph_Slider_ctor {
extern "C" void BSFixedString_ctor(void* self);

struct Slider {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiUniqueID;
};

extern "C" Slider* BGSCharacterMorph_Slider_ctor(Slider* self, uint32_t auiID)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    int i = 1;
    do {
        BSFixedString_ctor(p);
        p += 8;
        --i;
    } while (i >= 0);
    self->uiUniqueID = auiID;
    return self;
}
}   // namespace ns_BGSCharacterMorph_Slider_ctor

// @f4 0x14060c910
namespace ns_BSScrapArray_InteractionUtils_InteractionCombatData_dtor {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSFixedString_dtor(void* p);

struct Elem {
    uint8_t pad0[0x18];
    void* name;
    uint8_t tail[0x8];
};

struct Arr {
    uint64_t pad0;
    Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSScrapArray_InteractionUtils_InteractionCombatData_dtor

// @f4 0x14060c970  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_dtor_TESRace {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_dtor_TESRace(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_dtor_TESRace

// @f4 0x14060c9b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_dtor {
struct BGSColorForm;  // BGSColorForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSColorForm*, BSTArrayHeapAllocator>
struct BGSColorFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSColorForm_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSColorFormPtrArray::BSTArray_BGSColorForm_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_dtor

// @f4 0x14060c9f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_dtor {
struct BGSTextureSet;  // BGSTextureSet
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>
struct BGSTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSTextureSet_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSTextureSetPtrArray::BSTArray_BGSTextureSet_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_dtor

// @f4 0x14060ca30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSCharacterMorph_FacialBoneRegion_BSTArrayHeapAllocator_dtor {
struct BGSCharacterMorph_FacialBoneRegion;  // BGSCharacterMorph::FacialBoneRegion
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_FacialBoneRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSCharacterMorph_FacialBoneRegion_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterMorph_FacialBoneRegionPtrArray::BSTArray_BGSCharacterMorph_FacialBoneRegion_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSCharacterMorph_FacialBoneRegion_BSTArrayHeapAllocator_dtor

// @f4 0x14060ca70  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_dtor {
struct TESNPC;  // TESNPC
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESNPC_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESNPCPtrArray::BSTArray_TESNPC_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_dtor

// @f4 0x14060cab0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AnimationStanceNodeLocationData_NiPoint3 {
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// The array's heap block, ended by the engine's destructor for it.
struct HeapBlock : BSTArrayHeapAllocator {
    ~HeapBlock() throw() { BSTArrayHeapAllocator_dtor(this); }
};

// The array's element count, ended by the engine's destructor for it.
struct ElementCount : BSTArrayBase {
    ~ElementCount() throw() { BSTArrayBase_dtor(this); }
};

struct ItemPart;
void AnimationStanceNodeLocationData_NiPoint3_dtor(ItemPart* part) throw();

// The part of an element that needs ending; 36 bytes.
struct ItemPart {
    ~ItemPart() throw() { AnimationStanceNodeLocationData_NiPoint3_dtor(this); }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
};

// A 40-byte element: a number and the part after it.
struct Item {
    uint32_t unk00;
    ItemPart part;
};

// An array of the elements, laid out as the engine's dynamic array.
struct ItemArray : HeapBlock, ElementCount {
    ~ItemArray() throw();

    // Ends a run of elements.
    static void Destroy(Item* items, uint32_t count) throw()
    {
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~Item();
        }
    }
};

// Ends the elements and frees the storage, then ends the count and the heap block.
ItemArray::~ItemArray() throw()
{
    if (data) {
        Destroy(static_cast<Item*>(data), size);
        Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_dtor_AnimationStanceNodeLocationData_NiPoint3

// @f4 0x14060cb20  bscore/BSTArray.inl:155
namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_dtor {
// The engine's pooled string handle.  src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// An element of the array; its fields are not identified yet.
struct EquipSlotData
{
    uint64_t pEquipSlot;
    BSFixedString unk08;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x14060cb20
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<EquipSlotData, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_dtor

// @f4 0x14060cb90  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_InteractionUtils {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSFixedString_dtor(void* p);

struct Elem {
    uint8_t pad0[0x18];
    void* name;
    uint8_t tail[0x8];
};

struct Arr {
    uint64_t pad0;
    Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSTArray_dtor_InteractionUtils

// @f4 0x14060cbf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESRace_MOVEMENT_SPEED_OVERRIDE_BSTArrayHeapAllocator_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_TESRace_MOVEMENT_SPEED_OVERRIDE_BSTArrayHeapAllocator_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_TESRace_MOVEMENT_SPEED_OVERRIDE_BSTArrayHeapAllocator_dtor

// @f4 0x14060cc30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_dtor {
void BSFixedString_dtor(uint64_t);
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_dtor(int64_t *self)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedStringCS_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_dtor

// @f4 0x14060ce20  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_Slider {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_Slider(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_Slider(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_Slider(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_Slider

// @f4 0x14060cee0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESRace {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESRace(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESRace(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESRace(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESRace

// @f4 0x14060cfa0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BONE_MODIFIER_MIN_MAX {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BONE_MODIFIER_MIN_MAX(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BONE_MODIFIER_MIN_MAX(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BONE_MODIFIER_MIN_MAX(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BONE_MODIFIER_MIN_MAX

// @f4 0x14060d070  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BoneBaseScales {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BoneBaseScales(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BoneBaseScales(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BoneBaseScales(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BoneBaseScales

// @f4 0x14060d140  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TransformMinMax {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_TransformMinMax(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_TransformMinMax(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_TransformMinMax(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TransformMinMax

// @f4 0x14060d360  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESRace_17_dtor {
class TESRace;


// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESRace, 17>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(17);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESRace_17_dtor

// @f4 0x14060d420
namespace ns_LoadedSubGraphData_dtor {
struct Allocator
{
    void* unk00;
    void* data;
    uint32_t capacity;
    uint32_t unk14;
};

struct Base
{
    uint32_t size;
};

struct Object
{
    Allocator allocator;
    Base base;
};

struct BSFixedString
{
    void* pData;
};

struct LoadedSubGraphData
{
    Object ActorKeywordA;
    Object TargetKeywordsA;
    BSFixedString cGraphName;
    uint64_t AnimationPathsA_pScrapHeap;
};

void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(void* field);
void BSFixedString_dtor(BSFixedString* str);
void BSScrapArrayAllocator_Deallocate(Object* array);
void BSTArrayBase_dtor(Base* base);

static inline void ClearArray(Object* array)
{
    if (array->allocator.data)
    {
        BSScrapArrayAllocator_Deallocate(array);
        array->base.size = 0;
    }
}

void LoadedSubGraphData_dtor(LoadedSubGraphData* owner)
{
    BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor(&owner->AnimationPathsA_pScrapHeap);
    BSFixedString_dtor(&owner->cGraphName);
    ClearArray(&owner->TargetKeywordsA);
    BSTArrayBase_dtor(&owner->TargetKeywordsA.base);
    ClearArray(&owner->ActorKeywordA);
    BSTArrayBase_dtor(&owner->ActorKeywordA.base);
}
}   // namespace ns_LoadedSubGraphData_dtor

// @f4 0x14060d490
namespace ns_BGSCharacterMorph_Preset_dtor {
// BSFixedString destructor.
void BSFixedStringCS_dtor(FixedString* string);
// Destructor of the member at +8.
void BSFixedString_dtor(void* member);

// A named entry: the name, then its data.
struct Preset {
    FixedString name;  // 00
    char data[8];               // 08

    void BGSCharacterMorph_Preset_dtor();
};

// Destructor: destroy the data, then the name.
void Preset::BGSCharacterMorph_Preset_dtor()
{
    BSFixedString_dtor(data);
    BSFixedStringCS_dtor(&name);
}
}   // namespace ns_BGSCharacterMorph_Preset_dtor

// @f4 0x14060d690  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSDebris_operator_call {
// src: RTTI
class BGSDebris : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSDebris.
BGSDebris* TESForm_DefaultFormIDResolver_BGSDebris_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSDebris*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSDebris_operator_call

// @f4 0x14060d6c0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSMovementType_operator_call {
// src: RTTI
class BGSMovementType : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMovementType.
BGSMovementType* TESForm_DefaultFormIDResolver_BGSMovementType_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSMovementType*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSMovementType_operator_call

// @f4 0x14060d6f0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESRace_operator_call {
// src: RTTI
class TESRace : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESRace.
TESRace* TESForm_DefaultFormIDResolver_TESRace_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESRace*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESRace_operator_call

// @f4 0x14060d730  bscore/bsthashmaputils.h:36
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*, void*);

int BSContainer_HashMapDeleter_operator_call_BONE_MODIFIER_MIN_MAX(void* apArg1, void* apArg2, void* apArg3)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence, apArg3);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg3, 0);
    return 1;
}

// @f4 0x14060d780  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BoneBaseScales {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*, void*);

int BSContainer_HashMapDeleter_operator_call_BoneBaseScales(void* apArg1, void* apArg2, void* apItem)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence, apItem);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apItem, 0);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BoneBaseScales

// @f4 0x14060d7d4
namespace ns_TESRace_vector_deleting_dtor {
struct TESRacePrimaryBase {
    virtual ~TESRacePrimaryBase();
    char pad[0x18];
};

struct TESRaceSecondaryBase {
    virtual ~TESRaceSecondaryBase();
};

class TESRace : public TESRacePrimaryBase, public TESRaceSecondaryBase {
public:
    // src: RTTI 0x14060d7d4
    virtual ~TESRace();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESRace>();
}   // namespace ns_TESRace_vector_deleting_dtor

// @f4 0x14060d7e0
namespace ns_TESRace_vector_deleting_dtor_2 {


// src: reasoned layout of the components preceding TESDescription
class RaceFormWithName : public TESForm
{
public:
    TESFullName name;
};

class TESRace : public RaceFormWithName, public TESDescription
{
public:
    virtual ~TESRace();
};

// src: RTTI, TESRace slot zero through TESDescription
TESRace::~TESRace()
{
}
}   // namespace ns_TESRace_vector_deleting_dtor_2

// @f4 0x14060d7ec
namespace ns_TESRace_vector_deleting_dtor_3 {
struct TESRacePrimaryBase {
    virtual ~TESRacePrimaryBase();
    char pad[0x40];
};

struct TESRaceSecondaryBase {
    virtual ~TESRaceSecondaryBase();
};

class TESRace : public TESRacePrimaryBase, public TESRaceSecondaryBase {
public:
    // src: RTTI 0x14060d7ec
    virtual ~TESRace();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESRace>();
}   // namespace ns_TESRace_vector_deleting_dtor_3

// @f4 0x14060d7f8
namespace ns_TESRace_vector_deleting_dtor_4 {
struct TESRacePrimaryBase {
    virtual ~TESRacePrimaryBase();
    char pad[0x50];
};

struct TESRaceSecondaryBase {
    virtual ~TESRaceSecondaryBase();
};

class TESRace : public TESRacePrimaryBase, public TESRaceSecondaryBase {
public:
    // src: RTTI 0x14060d7f8
    virtual ~TESRace();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESRace>();
}   // namespace ns_TESRace_vector_deleting_dtor_4

// @f4 0x14060d804
namespace ns_TESRace_vector_deleting_dtor_5 {
struct TESRacePrimaryBase {
    virtual ~TESRacePrimaryBase();
    char pad[0x60];
};

struct TESRaceSecondaryBase {
    virtual ~TESRaceSecondaryBase();
};

class TESRace : public TESRacePrimaryBase, public TESRaceSecondaryBase {
public:
    // src: RTTI 0x14060d804
    virtual ~TESRace();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESRace>();
}   // namespace ns_TESRace_vector_deleting_dtor_5

// @f4 0x14060d810
namespace ns_TESRace_vector_deleting_dtor_6 {
struct TESRacePrimaryBase {
    virtual ~TESRacePrimaryBase();
    char pad[0x70];
};

struct TESRaceSecondaryBase {
    virtual ~TESRaceSecondaryBase();
};

class TESRace : public TESRacePrimaryBase, public TESRaceSecondaryBase {
public:
    // src: RTTI 0x14060d810
    virtual ~TESRace();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESRace>();
}   // namespace ns_TESRace_vector_deleting_dtor_6

// @f4 0x14060d850
namespace ns_BSTArray_scalar_deleting_dtor_Group {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_Group(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_Group

// @f4 0x14060d8d0
namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BGSColorForm_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x14060d950
namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BGSTextureSet_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x14060d9d0
namespace ns_BSTArray_scalar_deleting_dtor_FacialBoneRegion {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_FacialBoneRegion(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_FacialBoneRegion

// @f4 0x14060da50
namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_TESNPC_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x14060dad0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Slider {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_Slider(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Slider

// @f4 0x14060db20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESRace {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_TESRace(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESRace

// @f4 0x14060db70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BONE_MODIFIER_MIN_MAX {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BONE_MODIFIER_MIN_MAX(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BONE_MODIFIER_MIN_MAX

// @f4 0x14060dbd0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BoneBaseScales {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BoneBaseScales(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BoneBaseScales

// @f4 0x14060dc30
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TransformMinMax {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_TransformMinMax(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TransformMinMax

// @f4 0x14060dc90
namespace ns_BSTTuple_scalar_deleting_dtor_AnimationStanceNodeLocationData_NiPoint3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member4
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4 k4;
};
void AnimationStanceNodeLocationData_NiPoint3_dtor(void* apThis);

Object* BSTTuple_scalar_deleting_dtor_AnimationStanceNodeLocationData_NiPoint3(Object* apThis, unsigned int auiFlags)
{
	AnimationStanceNodeLocationData_NiPoint3_dtor(&apThis->k4);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_AnimationStanceNodeLocationData_NiPoint3

// @f4 0x14060dcf0
namespace ns_ConcreteFormFactory_TESRace_17_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESRace_17_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESRace; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESRace(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESRace_17_vftable;
    IFormFactory_UnregisterFormFactory(17);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESRace_17_scalar_deleting_dtor

// @f4 0x14060dd60
namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESRace_17_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESRace; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESRace(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESRace_17_vftable;
    IFormFactory_UnregisterFormFactory(17);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_scalar_deleting_dtor

// @f4 0x14060ddd0
namespace ns_BGSBehaviorGraphModel_scalar_deleting_dtor {
class BGSBehaviorGraphModel;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void TESModel_dtor(BGSBehaviorGraphModel* model);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

class BGSBehaviorGraphModel
{
public:
    // Releases the base-class state and, when the delete flag is set, the object's memory. Returns this.
    BGSBehaviorGraphModel* BGSBehaviorGraphModel_scalar_deleting_dtor(uint32_t deleteFlags);
};

BGSBehaviorGraphModel* BGSBehaviorGraphModel::BGSBehaviorGraphModel_scalar_deleting_dtor(uint32_t deleteFlags)
{
    TESModel_dtor(this);
    if (deleteFlags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace ns_BGSBehaviorGraphModel_scalar_deleting_dtor

// @f4 0x14060de30
namespace ns_BGSTextureModel_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESModel_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTextureModel_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESModel_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTextureModel_scalar_deleting_dtor

// @f4 0x14060de90
namespace ns_TESRace_BodyMorphData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESRace_BodyMorphData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESRace_BodyMorphData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESRace_BodyMorphData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESRace_BodyMorphData_scalar_deleting_dtor

// @f4 0x14060def0
namespace ns_EquipSlotData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* EquipSlotData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_EquipSlotData_scalar_deleting_dtor

// @f4 0x14060df50
namespace ns_TESRace_FaceRelatedData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESRace_FaceRelatedData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESRace_FaceRelatedData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESRace_FaceRelatedData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESRace_FaceRelatedData_scalar_deleting_dtor

// @f4 0x14060dfb0
namespace ns_BGSCharacterTint_Template_Groups_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct RecordArray;
void BGSCharacterTint_Template_Groups_dtor(RecordArray* array);

RecordArray* BGSCharacterTint_Template_Groups_scalar_deleting_dtor(RecordArray* array, uint32_t deleteFlags)
{
    BGSCharacterTint_Template_Groups_dtor(array);
    if (deleteFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, array, false);
    }
    return array;
}
}   // namespace ns_BGSCharacterTint_Template_Groups_scalar_deleting_dtor

// @f4 0x14060e010
namespace ns_InteractionUtils_InteractionCombatData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* InteractionUtils_InteractionCombatData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x18);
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
}   // namespace ns_InteractionUtils_InteractionCombatData_scalar_deleting_dtor

// @f4 0x14060e070
namespace ns_BGSCharacterMorph_Preset_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);
void BSFixedStringCS_dtor(void*);

void* BGSCharacterMorph_Preset_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
    BSFixedStringCS_dtor(apArg1);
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
}   // namespace ns_BGSCharacterMorph_Preset_scalar_deleting_dtor

// @f4 0x14060e0e0
namespace ns_TESRace_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESRace_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESRace_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESRace_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESRace_scalar_deleting_dtor

// @f4 0x14060e140  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_Add_TESRace {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_Add_TESRace(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_Add_TESRace

// @f4 0x14060e1a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSColorForm_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_Add

// @f4 0x14060e200  bscore/BSTArray.inl:602
namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Add_TESRace {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Add_TESRace(KeywordPointerArray* array, Keyword* const& amValue)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(amValue);
    return index;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSTArrayHeapAllocator_Add_TESRace

// @f4 0x14060e260  bscore/BSTArray.inl:602
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_TESRace {
// BSTArray<BGSKeyword *, BSScrapArrayAllocator>::Add  // src: PDB 1.10.155

extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

class ScrapHeap;        // src: PDB 1.10.155
struct BGSKeyword;      // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct ScrapArrayAllocator {
    ScrapHeap* pScrapHeap;
    BGSKeyword** pBuffer;
    uint32_t uiAllocSize;
};

// BSTArray<BGSKeyword *, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct KeywordScrapArray {
    ScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor {
    const void* __vftable;
    ScrapArrayAllocator* pAllocator;
};

int BSTArrayBase_AddUninitialized(BSTArrayBase* array, ScrapAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

uint32_t BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_TESRace(KeywordScrapArray* self, BGSKeyword** amValue)
{
    ScrapAllocatorFunctor functor;
    functor.__vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.pAllocator = &self->allocator;
    uint32_t uiAllocSize = self->allocator.uiAllocSize;
    uint32_t result = BSTArrayBase_AddUninitialized(&self->base, &functor, uiAllocSize, 8);
    BGSKeyword** dest = &self->allocator.pBuffer[result];
    if (dest != nullptr)
        *dest = *amValue;
    return result;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_TESRace

// @f4 0x14060e2c0  bscore/BSTArray.inl:602
namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_Add_TESRace {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_BGSTextureSet_BSTArrayHeapAllocator_Add_TESRace(KeywordPointerArray* array, Keyword* const& amValue)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(amValue);
    return index;
}
}   // namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_Add_TESRace

// @f4 0x14060e320  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_Add_TESRace_2 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSTextureSet_BSTArrayHeapAllocator_Add_TESRace_2(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_Add_TESRace_2

// @f4 0x14060e380  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSCharacterMorph_FacialBoneRegion_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSCharacterMorph_FacialBoneRegion_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSCharacterMorph_FacialBoneRegion_BSTArrayHeapAllocator_Add

// @f4 0x14060e3e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESNPC_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_Add

// @f4 0x14060e440  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESRace_MOVEMENT_SPEED_OVERRIDE_BSTArrayHeapAllocator_Add {
// addr: 0x14060e440
// src: PC_PDB_2019 0x14060e440
// src: reasoned from disassembly and shared BSTArray RTTI

struct MOVEMENT_SPEED_OVERRIDE { void* pMoveType; float s[7][4]; };
struct LocalA : public BSTArrayHeapAllocator { BSTArrayBase base; };

uint32_t BSTArray_TESRace_MOVEMENT_SPEED_OVERRIDE_BSTArrayHeapAllocator_Add(LocalA* arr, MOVEMENT_SPEED_OVERRIDE const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->base.AddUninitialized(functor, arr->capacity, sizeof(MOVEMENT_SPEED_OVERRIDE));
    if (index != 0xffffffff)
    {
        MOVEMENT_SPEED_OVERRIDE* pEntry = (MOVEMENT_SPEED_OVERRIDE*)arr->data + index;
        if (pEntry)
        {
            pEntry->pMoveType = aValue->pMoveType;
            float (*d)[4] = pEntry->s;
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    d[i][j] = aValue->s[i][j];
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESRace_MOVEMENT_SPEED_OVERRIDE_BSTArrayHeapAllocator_Add

// @f4 0x14060e4f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);
extern void BSFixedStringCS_ctor_2(void* pDst, const void* pSrc);
extern void BSFixedString_ctor_2(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor_Heap {
    void* m_o00;
    void* m_o08;
};

struct Preset {
    uint64_t m_o00;
    uint64_t m_o08;
    uint64_t m_o10;
    uint8_t m_o18;
    uint8_t m_o19[3];
    uint32_t m_o1c;
};

struct Array {
    Preset* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_Add(Array* pThis, const Preset* aValue) {
    BSTArrayAllocatorFunctor_Heap functor;
    functor.m_o00 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o08 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(pThis->m_o10, &functor, pThis->m_o08, 0x20);
    functor.m_o00 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != (uint32_t)-1) {
        Preset* pElem = &pThis->m_o00[(uint64_t)idx];
        if (pElem) {
            BSFixedStringCS_ctor_2(&pElem->m_o00, &aValue->m_o00);
            BSFixedString_ctor_2(&pElem->m_o08, &aValue->m_o08);
            pElem->m_o10 = aValue->m_o10;
            pElem->m_o18 = aValue->m_o18;
            pElem->m_o1c = aValue->m_o1c;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_Add

// @f4 0x14060e5b0  shared/tesforms/character/BGSCharacterMorph.h:210
namespace ns_BGSCharacterMorph_FacialBoneRegion_AddAssociatedMorphSlider {
struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

struct FacialBoneRegion
{
    char pad00[0x70];
    Array AssociatedMorphSlidersA;     // 0x70

    void BGSCharacterMorph_FacialBoneRegion_AddAssociatedMorphSlider(uint32_t value);
};

void FacialBoneRegion::BGSCharacterMorph_FacialBoneRegion_AddAssociatedMorphSlider(uint32_t auiID)
{
    Array* array = &AssociatedMorphSlidersA;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        uint32_t* item = (uint32_t*)array->data + index;
        if (item)
            *item = auiID;
    }
}
}   // namespace ns_BGSCharacterMorph_FacialBoneRegion_AddAssociatedMorphSlider

// @f4 0x14060e610  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_AddUninitialized_TESRace {
struct BGSCharacterMorph_Group;  // BGSCharacterMorph::Group

// BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterMorph_GroupPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterMorph_Group*));
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_AddUninitialized_TESRace

// @f4 0x14060e650  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_AddUninitialized {
struct BGSColorForm;  // BGSColorForm

// BSTArray<BGSColorForm*, BSTArrayHeapAllocator>
struct BGSColorFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSColorFormPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSColorForm*));
}
}   // namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14060e690  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_AddUninitialized {
struct BGSTextureSet;  // BGSTextureSet

// BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>
struct BGSTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTextureSetPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSTextureSet*));
}
}   // namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14060e6d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSCharacterMorph {
struct BGSCharacterMorph_FacialBoneRegion;  // BGSCharacterMorph::FacialBoneRegion

// BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_FacialBoneRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterMorph_FacialBoneRegionPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterMorph_FacialBoneRegion*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSCharacterMorph

// @f4 0x14060e710  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_AddUninitialized {
struct TESNPC;  // TESNPC

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESNPCPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESNPC*));
}
}   // namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14060e750  bscore/BSTArray.inl:731
namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_AddUninitialized {
struct EquipSlotData;  // EquipSlotData

// BSTArray<EquipSlotData, BSTArrayHeapAllocator>
struct EquipSlotDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquipSlotDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(EquipSlotData) */);
}
}   // namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14060e790  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESRace {
struct TESRace_MOVEMENT_SPEED_OVERRIDE;  // TESRace::MOVEMENT_SPEED_OVERRIDE

// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>
struct TESRace_MOVEMENT_SPEED_OVERRIDEArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESRace_MOVEMENT_SPEED_OVERRIDEArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 120  /* sizeof(TESRace::MOVEMENT_SPEED_OVERRIDE) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESRace

// @f4 0x14060e7d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_AddUninitialized {
struct BGSCharacterMorph_Preset;  // BGSCharacterMorph::Preset

// BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>
struct BGSCharacterMorph_PresetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterMorph_PresetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BGSCharacterMorph::Preset) */);
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14060e810  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_Slider {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_Slider(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_Slider

// @f4 0x14060e860  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESRace {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESRace(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESRace

// @f4 0x14060e8b0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BONE_MODIFIER_MIN_MAX {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BONE_MODIFIER_MIN_MAX(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BONE_MODIFIER_MIN_MAX

// @f4 0x14060e900  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BoneBaseScales {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BoneBaseScales(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BoneBaseScales

// @f4 0x14060e950  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_Clear_TESRace {
struct BGSCharacterMorph_Group;  // BGSCharacterMorph::Group

// BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterMorph_GroupPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_Clear_TESRace

// @f4 0x14060e980  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_Clear {
struct BGSColorForm;  // BGSColorForm

// BSTArray<BGSColorForm*, BSTArrayHeapAllocator>
struct BGSColorFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSColorFormPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_Clear

// @f4 0x14060e9b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_Clear {
struct BGSTextureSet;  // BGSTextureSet

// BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>
struct BGSTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSTextureSetPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_Clear

// @f4 0x14060e9e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSCharacterMorph_FacialBoneRegion_BSTArrayHeapAllocator_Clear {
struct BGSCharacterMorph_FacialBoneRegion;  // BGSCharacterMorph::FacialBoneRegion

// BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_FacialBoneRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterMorph_FacialBoneRegionPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSCharacterMorph_FacialBoneRegion_BSTArrayHeapAllocator_Clear

// @f4 0x14060ea10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_Clear {
struct TESNPC;  // TESNPC

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESNPCPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_Clear

// @f4 0x14060ea40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AnimationStanceNodeLocationData_NiPoint3 {
extern "C" void AnimationStanceNodeLocationData_NiPoint3_dtor(void* member);

struct Elem {
    uint8_t pad00[0x4];
    uint8_t member[0x24];
    ~Elem() { AnimationStanceNodeLocationData_NiPoint3_dtor(member); }
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool dealloc);
};

// Destroys all array elements via AnimationStanceNodeLocationData_NiPoint3_dtor and optionally frees the buffer.
// src: reasoned name
void ElementArray::ClearElements(bool abFreeMemory) {
    if (data) {
        if (size) {
            DestroyItems((Elem*)data, size);
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AnimationStanceNodeLocationData_NiPoint3

// @f4 0x14060eab0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedString_dtor(void* member);

struct Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x8];
    ~Elem() { BSFixedString_dtor(member); }
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool dealloc);
};

// Destroys all array elements via BSFixedString_dtor and optionally frees the buffer.
// src: reasoned name
void ElementArray::ClearElements(bool abFreeMemory) {
    if (data) {
        if (size) {
            DestroyItems((Elem*)data, size);
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_Clear

// @f4 0x14060eb20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_InteractionUtils {

struct Entry
{
    uint64_t recordKey;
    void* record;
    uint64_t recordFlags;
    FixedString name;
    uint64_t recordState;
};

struct ScrapEntryArray
{
    void* heap;
    Entry* entries;
    uint32_t capacity;
    uint32_t countPadding;
    uint32_t count;

    void BSTArray_Clear_InteractionUtils(bool releaseStorage);
};

void BSFixedString_dtor(FixedString* name);
void BSScrapArrayAllocator_Deallocate(ScrapEntryArray* array);

void ScrapEntryArray::BSTArray_Clear_InteractionUtils(bool abFreeMemory)
{
    Entry* entry = entries;
    if (entry)
    {
        const uint32_t entryCount = count;
        if (entryCount)
        {
            size_t remaining = entryCount;
            do
            {
                BSFixedString_dtor(&entry->name);
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory)
        {
            BSScrapArrayAllocator_Deallocate(this);
        }
        count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_InteractionUtils

// @f4 0x14060eb90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESRace_MOVEMENT_SPEED_OVERRIDE_BSTArrayHeapAllocator_Clear {
struct TESRace_MOVEMENT_SPEED_OVERRIDE;  // TESRace::MOVEMENT_SPEED_OVERRIDE

// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>
struct TESRace_MOVEMENT_SPEED_OVERRIDEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESRace_MOVEMENT_SPEED_OVERRIDEArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESRace_MOVEMENT_SPEED_OVERRIDE_BSTArrayHeapAllocator_Clear

// @f4 0x14060ebc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_Clear {
void BSFixedString_dtor(uint64_t);
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_Clear(int64_t *self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedStringCS_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_Clear

// @f4 0x14060ec60  shared/tesforms/character/TESRace.cpp:415
extern "C" {
void __fastcall BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
void __fastcall BSScrapArrayAllocator_Deallocate(void* alloc);
extern const char str_empty[];
void* __fastcall BSFixedString_operator_shl(void* s, const char* rhs);
void __fastcall BSFixedString_dtor(void* s);
}

struct FStrItem {
    const char* s;
    __forceinline ~FStrItem() { BSFixedString_dtor(this); }
};
struct FStrPage {
    FStrItem items[32];
    FStrPage* next;
};
struct FStrArena {
    uint64_t unk00;
    FStrPage* head;
    FStrPage** tailNext;
    FStrPage* tail;
    FStrPage* freeList;
    FStrItem* headPtr;
    FStrItem* curItem;
    uint32_t count;
    void PopFrontPage(FStrPage* cur, FStrPage* next) {
        if (cur == tail) {
            headPtr = 0; curItem = 0; tailNext = &head; tail = 0;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }
    __forceinline void ClearAll() {
        while (count != 0) {
            curItem->~FStrItem();
            FStrPage* cur = head;
            ++curItem;
            if (curItem >= &cur->items[32]) {
                PopFrontPage(cur, cur->next);
            }
            --count;
        }
        while (head != 0) {
            PopFrontPage(head, head->next);
        }
        tail = 0; headPtr = 0; curItem = 0; tailNext = &head;
        while (freeList != 0) {
            FStrPage* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
};
struct LocalScrapArr {
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1c;
};
struct ArenaOwner {
    LocalScrapArr arr0;
    LocalScrapArr arr1;
    const char* label;
    FStrArena arena;
    // src: PC_PDB_2019 0x14060ec60
    void ResetOwner();
};
void ArenaOwner::ResetOwner() {
    if (arr0.data) {
        BSScrapArrayAllocator_Deallocate(&arr0);
        arr0.size = 0;
    }
    if (arr1.data) {
        BSScrapArrayAllocator_Deallocate(&arr1);
        arr1.size = 0;
    }
    BSFixedString_operator_shl(&label, str_empty);
    arena.ClearAll();
}

// @f4 0x14060edf0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BONE_MODIFIER_MIN_MAX {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BONE_MODIFIER_MIN_MAX(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BONE_MODIFIER_MIN_MAX

// @f4 0x14060ee40  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BoneBaseScales {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct Target {
    BSFixedString str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BoneBaseScales(Target* apEntry, uint64_t apNext, const void* aKey, const uint64_t* aValue)
{
    if (apEntry == nullptr) {
        return;
    }
    BSFixedString_ctor_2(&apEntry->str, aKey);
    uint64_t v = *aValue;
    apEntry->unk10 = apNext;
    apEntry->unk08 = v;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BoneBaseScales

// @f4 0x14060ee90  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESRace_17_Create {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}


// TESRace: a form class (0x6D8 bytes).
class TESRace {
public:
    // TESRace::TESRace  // src: modding community (Buffout 4 PDB)
    TESForm* TESRace_ctor();
};

// ConcreteFormFactory<TESRace, 17>: makes the forms of type 17.
class TESRaceFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new TESRace.
TESForm* TESRaceFormFactory::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x6D8, 0, false);  // sizeof(TESRace)
    if (memory) {
        return static_cast<TESRace*>(memory)->TESRace_ctor();
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESRace_17_Create

// @f4 0x14060eee0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_Slider {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_Slider(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_Slider

// @f4 0x14060ef20  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESRace {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESRace(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESRace

// @f4 0x14060ef60  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BONE_MODIFIER_MIN_MAX {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BONE_MODIFIER_MIN_MAX(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BONE_MODIFIER_MIN_MAX

// @f4 0x14060efa0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BoneBaseScales {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BoneBaseScales(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BoneBaseScales

// @f4 0x14060f080  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_AnimationStanceNodeLocationData {
template <class T> class AnimationStanceNodeLocationData {
public:
    T nodeLocationArray[3];
};
template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

extern void AnimationStanceNodeLocationData_NiPoint3_dtor(AnimationStanceNodeLocationData<NiPoint3>* locations);

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x14060f080
void BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> > Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        AnimationStanceNodeLocationData_NiPoint3_dtor(&first[i].second);
}
}   // namespace ns_BSTArray_DestructItems_AnimationStanceNodeLocationData

// @f4 0x14060f0d0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_DestructItems {
struct BSFixedString { ~BSFixedString(); void* data; };
struct KeyedString { void* key; BSFixedString value; };
struct KeyedStringArray { KeyedString* data; void DestroyRange(uint32_t index, uint32_t count); };
void KeyedStringArray::DestroyRange(uint32_t aiStartIndex, uint32_t aiCount) { KeyedString* p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) p[i].~KeyedString(); }
}   // namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_DestructItems

// @f4 0x14060f110  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_InteractionCombatData {
namespace InteractionUtils {
    struct InteractionCombatData {
        unsigned char interactionData[24];
        BSFixedString name;
        unsigned char combatData[8];
    };
}

class ScrapHeap;
extern void BSFixedString_dtor(BSFixedString* string);

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x14060f110
void BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    InteractionUtils::InteractionCombatData* first = static_cast<InteractionUtils::InteractionCombatData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        BSFixedString_dtor(&first[i].name);
    }
}
}   // namespace ns_BSTArray_DestructItems_InteractionCombatData

// @f4 0x14060f170  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_DestructItems {
class BSFixedString;
extern void BSFixedString_dtor(BSFixedString* morph) throw();
extern void BSFixedStringCS_dtor(BGSLocalizedString* name) throw();

class BSFixedString {
    const void* entry;
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
};
class BGSTextureSet;
class BGSCharacterMorph {
public:
    struct Preset {
        BGSLocalizedString name;
        BSFixedString morph;
        BGSTextureSet* textureSet;
        signed char flags;
        unsigned int id;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x14060f170
void BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BGSCharacterMorph::Preset Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_DestructItems

// @f4 0x14060f250  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Slider_TESRace_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Slider_TESRace_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Slider_TESRace_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterMorph_Slider_TESRace_2

// @f4 0x14060f2b0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESRace_IDLE_CHATTER_VALUE_TESRace_2 {
struct InternedName;

struct NameEntry
{
    const InternedName* key;
    void* value;
    NameEntry* next;
};

struct NameMap
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    NameEntry* chainEnd;

    NameEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESRace_IDLE_CHATTER_VALUE_TESRace_2(NameEntry* entries, uint32_t hash, const InternedName* const& key) const;
};

NameEntry* NameMap::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESRace_IDLE_CHATTER_VALUE_TESRace_2(NameEntry* apTable, uint32_t aHashValue, const InternedName* const& aKey) const
{
    NameEntry* found = 0;
    if (apTable)
    {
        NameEntry* entry = apTable + (size_t(capacity - 1) & size_t(aHashValue));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != chainEnd);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESRace_IDLE_CHATTER_VALUE_TESRace_2

// @f4 0x14060f310  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESRace_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_TESRace_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESRace_2

// @f4 0x14060f370  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_Slider {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_Slider(const HashMap* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Slider

// @f4 0x14060f400  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESRace {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_TESRace(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESRace

// @f4 0x14060f4a0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BONE_MODIFIER_MIN_MAX {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BONE_MODIFIER_MIN_MAX(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BONE_MODIFIER_MIN_MAX

// @f4 0x14060f5a0  shared/tesforms/character/TESRace.h:1009
namespace ns_TESRace_GetFormEditorID {
class TESRace;
extern "C" void* BSFixedString_QString(void* self);
extern "C" uint8_t str_empty;

extern "C" void* TESRace_GetFormEditorID(void* self)
{
    void* sub = reinterpret_cast<uint8_t*>(self) + 0x3A0;
    void* result = BSFixedString_QString(sub);
    if (result != nullptr) {
        return BSFixedString_QString(sub);
    }
    return &str_empty;
}
}   // namespace ns_TESRace_GetFormEditorID

// @f4 0x14060f5e0  shared/tesforms/character/TESRace.h:1007
namespace ns_TESRace_GetFormEditorIDLength {
struct TESRace;

struct TESRace
{
    uint8_t pad0[0x3a0];
    unsigned char m8; // +0x8
};

void BSFixedString_QLength(void*);

void TESRace_GetFormEditorIDLength(TESRace* apArg1)
{
    BSFixedString_QLength(&apArg1->m8);
}
}   // namespace ns_TESRace_GetFormEditorIDLength

// @f4 0x14060f5f0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESRace_17_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESRace;

const ENUM_FORM_ID kRACE = static_cast<ENUM_FORM_ID>(0x11);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESRace, kRACE>*)
{
    return kRACE;
}
}   // namespace ns_ConcreteFormFactory_TESRace_17_GetFormID

// @f4 0x14060f600  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESRace_17_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESRace_17_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESRace_17_GetFormName

// @f4 0x14060f610  bscore/BSTArray.inl:865
namespace ns_BSTArray_GetIndex_BGSCharacterMorph {
int64_t BSTArray_GetIndex_BGSCharacterMorph(uintptr_t rcx, uintptr_t aWhere)
{
    int64_t a = *reinterpret_cast<int64_t*>(aWhere);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace ns_BSTArray_GetIndex_BGSCharacterMorph

// @f4 0x14060f620  bscore/BSTArray.inl:546
namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_GetLast {
struct EquipSlotData
{
    uint8_t data[0x10];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct BSTArray_EquipSlotData_BSTArrayHeapAllocator_GetLast_Array
{
    EquipSlotData* BSTArray_EquipSlotData_BSTArrayHeapAllocator_GetLast();

    EquipSlotData* data;     // 0x00
    uint64_t      capacity; // 0x08
    uint32_t      size;     // 0x10
};

EquipSlotData* BSTArray_EquipSlotData_BSTArrayHeapAllocator_GetLast_Array::BSTArray_EquipSlotData_BSTArrayHeapAllocator_GetLast()
{
    return &data[size - 1];
}
}   // namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_GetLast

// @f4 0x14060f630  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_Slider {

struct ScatterTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_Slider(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::BSTScatterTableKernel_GetNewEntry_Slider(ScatterEntry* apTable)
{
    ScatterEntry* available = 0;
    const uint32_t freeSlots = freeCount;
    if (freeSlots)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* candidate = &apTable[freeHint];
            if (!candidate->next)
                available = candidate;
        } while (!available);
        freeCount = freeSlots - 1;
    }
    return available;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Slider

// @f4 0x14060f690  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESRace {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_TESRace(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESRace

// @f4 0x14060f6f0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BONE_MODIFIER_MIN_MAX {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BONE_MODIFIER_MIN_MAX(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BONE_MODIFIER_MIN_MAX

// @f4 0x14060f750  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BoneBaseScales {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BoneBaseScales(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BoneBaseScales

// @f4 0x14060f7b0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESRace;

const OBJECT_CATEGORY_TYPE kTESRaceObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    TESRace, static_cast<ENUM_FORM_ID>(0x11),
    static_cast<OBJECT_TYPE>(50), kTESRaceObjectCategory> TESRaceObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESRaceObjectFactory*)
{
    return kTESRaceObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_GetObjectCategory

// @f4 0x14060f7c0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESRace_17_50_5_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_GetObjectName

// @f4 0x14060f7d0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESRace;

const OBJECT_TYPE kTESRaceObjectType = static_cast<OBJECT_TYPE>(50);
typedef ConcreteObjectFormFactory<
    TESRace, static_cast<ENUM_FORM_ID>(0x11),
    kTESRaceObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> TESRaceObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESRaceObjectFactory*)
{
    return kTESRaceObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_GetObjectType

// @f4 0x14060f7e0  shared/tesforms/character/BGSBodyPart.h:195
namespace ns_BGSBodyPart_GetOnCrippleDecalCount {
// An object with a byte flag at offset 0x11E.
struct BGSBodyPart {
    uint8_t unk000[0x11E];
    bool Data_cOnCrippleDecalCount;

    bool BGSBodyPart_GetOnCrippleDecalCount();
};

// Returns the byte flag at 0x11E.
bool BGSBodyPart::BGSBodyPart_GetOnCrippleDecalCount()
{
    return Data_cOnCrippleDecalCount;
}
}   // namespace ns_BGSBodyPart_GetOnCrippleDecalCount

// @f4 0x14060f7f0  shared/tesforms/character/BGSBodyPart.h:192
namespace ns_BGSBodyPart_GetOnCrippleGenericDebrisCount {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x11B.
uint8_t BGSBodyPart_GetOnCrippleGenericDebrisCount(void* object)
{
    return *(static_cast<char*>(object) + 0x11B);
}
}   // namespace ns_BGSBodyPart_GetOnCrippleGenericDebrisCount

// @f4 0x14060f800  shared/tesforms/character/BGSBodyPart.h:193
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0xC8.
float BGSBodyPart_GetOnCrippleGenericDebrisScale(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0xC8);
}

// @f4 0x14060f810  shared/tesforms/character/TESRace.h:487
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt1A0By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[104]) & 0x1;
}

// @f4 0x14060f820  shared/tesforms/character/TESRace.h:448
namespace ns_TESRace_GetTESModel {
// src: reasoned name. Selects an indexed entry or a fallback entry.
int BSFixedString_QLength(void* field);

struct Item
{
    uint8_t pad[8];
    uint32_t field8;
};

void* TESRace_GetTESModel(uint8_t* self, int32_t aeSex, bool abChargen)
{
    int64_t n = aeSex;
    if (abChargen)
        n += 6;
    else
        n += 4;
    Item* item = (Item*)(self + n * 48);
    if (!BSFixedString_QLength(&item->field8))
        return self + 0xc0;
    return item;
}
}   // namespace ns_TESRace_GetTESModel

// @f4 0x14060f870  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESRace_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_TESRace_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESRace_Hash

// @f4 0x14060f9a0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_InitialReserve_TESRace {
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_BGSKeyword_BSScrapArrayAllocator_InitialReserve_TESRace(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_InitialReserve_TESRace

// @f4 0x14060fa60  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_MoveItems

// @f4 0x14060fa90  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_MoveItems {
struct BGSColorForm;  // BGSColorForm

// BSTArray<BGSColorForm*, BSTArrayHeapAllocator>
struct BGSColorFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSColorFormPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSColorForm*));
}
}   // namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_MoveItems

// @f4 0x14060fac0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_MoveItems {
struct BGSTextureSet;  // BGSTextureSet

// BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>
struct BGSTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSTextureSetPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSTextureSet*));
}
}   // namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_MoveItems

// @f4 0x14060faf0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BGSCharacterMorph {
struct BGSCharacterMorph_FacialBoneRegion;  // BGSCharacterMorph::FacialBoneRegion

// BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_FacialBoneRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSCharacterMorph_FacialBoneRegionPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSCharacterMorph_FacialBoneRegion*));
}
}   // namespace ns_BSTArray_MoveItems_BGSCharacterMorph

// @f4 0x14060fb20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_MoveItems {
struct TESNPC;  // TESNPC

// BSTArray<TESNPC*, BSTArrayHeapAllocator>
struct TESNPCPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESNPCPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESNPC*));
}
}   // namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_MoveItems

// @f4 0x14060fb50  bscore/BSTArray.inl:1478
namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_MoveItems {
struct EquipSlotData;  // EquipSlotData

// BSTArray<EquipSlotData, BSTArrayHeapAllocator>
struct EquipSlotDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EquipSlotDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(EquipSlotData) */);
}
}   // namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_MoveItems

// @f4 0x14060fb80  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESRace_MOVEMENT_SPEED_OVERRIDE_BSTArrayHeapAllocator_MoveItems {
struct TESRace_MOVEMENT_SPEED_OVERRIDE;  // TESRace::MOVEMENT_SPEED_OVERRIDE

// BSTArray<TESRace::MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator>
struct TESRace_MOVEMENT_SPEED_OVERRIDEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESRace_MOVEMENT_SPEED_OVERRIDEArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 120  /* sizeof(TESRace::MOVEMENT_SPEED_OVERRIDE) */);
}
}   // namespace ns_BSTArray_TESRace_MOVEMENT_SPEED_OVERRIDE_BSTArrayHeapAllocator_MoveItems

// @f4 0x14060fbb0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_Slider {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Slider()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Slider

// @f4 0x14060fbc0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESRace {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESRace()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESRace

// @f4 0x14060fbd0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BONE_MODIFIER_MIN_MAX {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BONE_MODIFIER_MIN_MAX()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BONE_MODIFIER_MIN_MAX

// @f4 0x14060fbe0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BoneBaseScales {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BoneBaseScales()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BoneBaseScales

// @f4 0x14060fbf0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TransformMinMax {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TransformMinMax()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TransformMinMax

// @f4 0x14060fc00  bsanimation/AnimationClipDataSingleton.h:88
namespace ns_AnimationClipDataSingleton_AnimationClipData_QAnimData {
class BoundAnimationData;
struct AnimationClipData {
    uint64_t pClipData;
    void* pAnimData;
    void* QAnimData();
};

void* AnimationClipData::QAnimData() {
    return pAnimData;
}
}   // namespace ns_AnimationClipDataSingleton_AnimationClipData_QAnimData

// @f4 0x14060fc10  shared/ai/BGSAttackData.h:66
namespace ns_BGSAttackData_QAttackChance {
// The object whose float value this accessor exposes; only the fields before
// the returned one are named here.
struct BGSAttackData
{
    void* vtable;      // 00
    uint64_t unk08;    // 08
    uint64_t Event;    // 10
    uint32_t Data_fDamageMult;    // 18
    float Data_fAttackChance;       // 1C
    float QAttackChance();
};

float BGSAttackData::QAttackChance()
{
    return Data_fAttackChance;
}
}   // namespace ns_BGSAttackData_QAttackChance

// @f4 0x14060fc20  shared/misc/GlobalFunc.h:633
namespace ns_FixedStrings_QAttackWinStart {
extern uint8_t FixedStrings_strAttackWinStart[];

// Returns the address of a static object.
void* FixedStrings_QAttackWinStart()
{
    return FixedStrings_strAttackWinStart;
}
}   // namespace ns_FixedStrings_QAttackWinStart

// @f4 0x14060fc30  shared/tesforms/character/BGSBodyPart.h:219
namespace ns_BGSBodyPart_QBloodImpactMaterial {
class BGSMaterialType;
struct BGSBodyPart {
    char m_pad_0x0[0x130];
    BGSMaterialType* pBloodImpactMaterial;
    BGSMaterialType* QBloodImpactMaterial();
};

BGSMaterialType* BGSBodyPart::QBloodImpactMaterial() { return pBloodImpactMaterial; }
}   // namespace ns_BGSBodyPart_QBloodImpactMaterial

// @f4 0x14060fc40  shared/tesforms/character/BGSCharacterMorph.h:202
namespace ns_BGSCharacterMorph_FacialBoneRegion_QBoneMinMaxMap {
struct FacialBoneRegion {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t Name;
    uint64_t cAssociatedMorphGroupName;
    uint64_t unk38;
    uint8_t unk40;
    void* QBoneMinMaxMap();
};

void* FacialBoneRegion::QBoneMinMaxMap() {
    return &unk40;
}
}   // namespace ns_BGSCharacterMorph_FacialBoneRegion_QBoneMinMaxMap

// @f4 0x14060fc50  shared/tesforms/character/BGSMovementType.h:63
namespace ns_BGSMovementType_QDefaultMaxSpeeds {
struct BGSMovementType {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MovementTypeData_TypeName;
    uint8_t unk28;
    void* QDefaultMaxSpeeds();
};

void* BGSMovementType::QDefaultMaxSpeeds() {
    return &unk28;
}
}   // namespace ns_BGSMovementType_QDefaultMaxSpeeds

// @f4 0x14060fc60  shared/tesforms/character/BGSBodyPart.h:217
namespace ns_BGSBodyPart_QDismemberBloodArt {
class BGSArtObject;
struct BGSBodyPart {
    char m_pad_0x0[0x128];
    BGSArtObject* pDismemberBlood;
    BGSArtObject* QDismemberBloodArt();
};

BGSArtObject* BGSBodyPart::QDismemberBloodArt() { return pDismemberBlood; }
}   // namespace ns_BGSBodyPart_QDismemberBloodArt

// @f4 0x14060fc70  bsanimation/AnimationClipDataSingleton.h:345
namespace ns_BoundAnimationData_QDuration {
// The object whose float value this accessor exposes; only the fields before
// the returned one are named here.
struct BoundAnimationData
{
    void* vtable;      // 00
    uint64_t Translation_InterpolatorDataA;    // 08
    uint64_t unk10;    // 10
    uint64_t Rotation_InterpolatorDataA;    // 18
    uint64_t unk20;    // 20
    uint64_t AnimationFilepath;    // 28
    float Duration;       // 30
    float QDuration();
};

float BoundAnimationData::QDuration()
{
    return Duration;
}
}   // namespace ns_BoundAnimationData_QDuration

// @f4 0x14060fc80  shared/ai/BGSAttackData.h:93
struct BGSAttackData
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int m_uiRefCount;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int Data_fDamageMult;
    unsigned int Data_fAttackChance;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int Data_uiFlags;
    bool QFlag(unsigned int mask) const;
};
bool BGSAttackData::QFlag(unsigned int mask) const
{
    return (Data_uiFlags & mask) != 0;
}

// @f4 0x14060fc90  shared/tesforms/character/BGSMovementType.h:65
namespace ns_BGSMovementType_QFlightAngleGain {
float BGSMovementType_QFlightAngleGain(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}
}   // namespace ns_BGSMovementType_QFlightAngleGain

// @f4 0x14060fca0  shared/tesforms/character/BGSMovementType.h:64
namespace ns_BGSMovementType_QFloatHeight {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x98.
float BGSMovementType_QFloatHeight(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x98);
}
}   // namespace ns_BGSMovementType_QFloatHeight

// @f4 0x14060fcb0  shared/tesforms/character/BGSCharacterMorph.h:86
namespace ns_BGSCharacterMorph_Slider_QID {
// Stand-in for the pointed-to type until include/ defines it.
struct Slider {
    uint8_t unknown0[16];
    int uiUniqueID;
    int QID();
};

// Reads the value through argument 1.
int Slider::QID() { return uiUniqueID; }
}   // namespace ns_BGSCharacterMorph_Slider_QID

// @f4 0x14060fcc0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_Slider(void* self) { return self; }

// @f4 0x14060fcd0  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_TESRace_IDLE_CHATTER_VALUE_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESRace_IDLE_CHATTER_VALUE_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESRace_IDLE_CHATTER_VALUE_QKey

// @f4 0x14060fce0  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BONE_MODIFIER_MIN_MAX {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_BONE_MODIFIER_MIN_MAX(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BONE_MODIFIER_MIN_MAX

// @f4 0x14060fcf0  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_Slider {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_Slider(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_Slider

// @f4 0x14060fd00  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESRace(void* self) { return self; }

// @f4 0x14060fd10  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BONE_MODIFIER_MIN_MAX {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BONE_MODIFIER_MIN_MAX(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_BONE_MODIFIER_MIN_MAX

// @f4 0x14060fd20  shared/ai/ActorValue.h:232
namespace ns_ActorValue_QMASS {
// ActorValue_QMASS: the pointer at +0x148 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    void*    value;  // 148
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QMASS()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QMASS

// @f4 0x14060fda0  shared/ai/ActorValue.h:277
namespace ns_ActorValue_QRESTORE_AP_RATE {
// ActorValue_QRESTORE_AP_RATE: the pointer at +0x2A8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    void*    value;  // 2A8
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRESTORE_AP_RATE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QRESTORE_AP_RATE

// @f4 0x14060fdc0  shared/ai/ActorValue.h:254
namespace ns_ActorValue_QRESTORE_CONDITION_RATE {
// ActorValue_QRESTORE_CONDITION_RATE: the pointer at +0x1F0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    void*    value;  // 1F0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRESTORE_CONDITION_RATE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QRESTORE_CONDITION_RATE

// @f4 0x14060fde0  shared/ai/ActorValue.h:276
namespace ns_ActorValue_QRESTORE_HEALTH_RATE {
// ActorValue_QRESTORE_HEALTH_RATE: the pointer at +0x2A0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    void*    value;  // 2A0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRESTORE_HEALTH_RATE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QRESTORE_HEALTH_RATE

// @f4 0x14060ff40  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Slider {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BGSCharacterMorph_Slider_BSTScatterTableHeapAllocator(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_Slider();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_Slider() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSCharacterMorph_Slider_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Slider

// @f4 0x140610050  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESRace {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESRace();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESRace() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESRace

// @f4 0x140610160  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BONE_MODIFIER_MIN_MAX {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESRace_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BONE_MODIFIER_MIN_MAX();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BONE_MODIFIER_MIN_MAX() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESRace_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BONE_MODIFIER_MIN_MAX

// @f4 0x140610270  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BoneBaseScales {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BGSCharacterMorph_BoneBaseScales(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BoneBaseScales();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BoneBaseScales() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BGSCharacterMorph_BoneBaseScales(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BoneBaseScales

// @f4 0x1406103c0  bscore/BSTArray.inl:1040
void BSTArray_BGSCharacterMorph_Group_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x140610420  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_Remove {
void BSTArray_BGSColorForm_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BGSColorForm_BSTArrayHeapAllocator_Remove

// @f4 0x140610480  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_Remove {
void BSTArray_BGSTextureSet_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_Remove

// @f4 0x1406104e0  bscore/BSTArray.inl:1040
void BSTArray_BGSCharacterMorph_FacialBoneRegion_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x140610540  bscore/BSTArray.inl:1040
namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_Remove {
void BSTArray_TESNPC_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_Remove

// @f4 0x1406105a0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_Remove {
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

class BGSEquipSlot;
struct EquipSlotData {
    BGSEquipSlot* equipSlot;
    BSFixedString name;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

template <>
// src: PC_PDB_2019 0x1406105a0
void BSTArray<EquipSlotData, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        EquipSlotData* item = static_cast<EquipSlotData*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~EquipSlotData();
            size = 0;
        }
    } else {
        EquipSlotData* item = static_cast<EquipSlotData*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~EquipSlotData();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(EquipSlotData));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_Remove

// @f4 0x140610670  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESRace {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESRace(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESRace(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESRace(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESRace

// @f4 0x1406106c0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESRace {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESRace(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESRace(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESRace(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESRace

// @f4 0x1406106e0  shared/tesforms/character/BGSCharacterMorph.h:206
namespace ns_BGSCharacterMorph_FacialBoneRegion_RemoveAllBones {
extern "C" void BSTScatterTableKernel_NoOpFunctor_TransformMinMax(void* self, void* other);
extern "C" void BSFixedString_dtor(void* self);

struct FacialBoneRegion {
    uint8_t unk00[0x4c];
    uint32_t BoneMinMaxMap_uiSize;
    uint32_t BoneMinMaxMap_uiFree;
    uint32_t BoneMinMaxMap_uiLastFree;
    uint8_t unk58[0x10];
    void* BoneMinMaxMap_pTable;
};

struct Elem {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BGSCharacterMorph_FacialBoneRegion_RemoveAllBones(FacialBoneRegion* self)
{
    Elem* rbx = static_cast<Elem*>(self->BoneMinMaxMap_pTable);
    if (rbx != nullptr) {
        uint32_t edi = self->BoneMinMaxMap_uiSize;
        if (edi != 0) {
            do {
                --edi;
                if (rbx->unk10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_TransformMinMax(rbx, &rbx->unk08);
                    rbx->unk10 = nullptr;
                    BSFixedString_dtor(rbx);
                }
                rbx = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
            } while (edi != 0);
        }
    } else {
        self->BoneMinMaxMap_uiSize = 0;
    }
    uint32_t eax = self->BoneMinMaxMap_uiSize;
    self->BoneMinMaxMap_uiFree = eax;
    self->BoneMinMaxMap_uiLastFree = eax;
}
}   // namespace ns_BGSCharacterMorph_FacialBoneRegion_RemoveAllBones

// @f4 0x140610760  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_BGSCharacterMorph {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveAt_BGSCharacterMorph(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveAt_BGSCharacterMorph(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveAt_BGSCharacterMorph

// @f4 0x140610800  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BGSCharacterMorph_FacialBoneRegion_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast_BGSCharacterMorph_FacialBoneRegion_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast_BGSCharacterMorph_FacialBoneRegion_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveFast_BGSCharacterMorph_FacialBoneRegion_BSTArrayIterator

// @f4 0x140610890  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BGSCharacterMorph_FacialBoneRegion_uint {
void BSTArray_RemoveFast_BGSCharacterMorph_FacialBoneRegion_uint(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BGSCharacterMorph_FacialBoneRegion_uint

// @f4 0x1406108f0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_RemoveFast {
class BSFixedString {
public:
    ~BSFixedString();
    uint64_t data;
};

struct Elem {
    uint64_t unk00;
    BSFixedString str;
};

struct Arr {
    Elem* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void BSTArray_EquipSlotData_BSTArrayHeapAllocator_RemoveFast(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t rem = arr->base.size - aiIndex - aiHowMany;
    uint32_t moveCount = aiHowMany;
    if (rem < aiHowMany) {
        moveCount = rem;
    }
    Elem* it = arr->data + aiIndex;
    if (aiHowMany) {
        size_t i = aiHowMany;
        do {
            it->str.~BSFixedString();
            ++it;
            --i;
        } while (i);
    }
    arr->base.MoveItems(arr->data, aiIndex, arr->base.size - moveCount, moveCount, sizeof(Elem));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_EquipSlotData_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1406109a0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_TESRace {
void BSTArray_RemoveFast_TESRace(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 120);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_TESRace

// @f4 0x140610a00  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESRace {
struct HashedNameTable
{
    char pad00[0x20];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned int* hash, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_TESRace(HashedNameTable* table, void* buckets, unsigned int hash, const char** name, bool* inserted);

// src: reasoned name (hashes the name and inserts it into the table)
void InsertHashedName(HashedNameTable* table, const char** aKey)
{
    unsigned int hash;
    bool inserted;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESRace(table, table->buckets, hash, aKey, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESRace

// @f4 0x140610a50  bscore/BSTArray.inl:451
namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSTextureSet_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BGSTextureSet_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_BGSTextureSet_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140610a90  bscore/BSTArray.inl:451
namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 32);
}
}   // namespace ns_BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140610b60  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterMorph_Slider_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Slider(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Slider_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Slider(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterMorph_Slider_BSTScatterTableHeapAllocator

// @f4 0x140610cb0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESRace(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESRace(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_BSTScatterTableHeapAllocator

// @f4 0x140610e00  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESRace_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BONE_MODIFIER_MIN_MAX(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESRace_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BONE_MODIFIER_MIN_MAX(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESRace_2

// @f4 0x140610f50  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BGSCharacterMorph_BoneBaseScales {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BoneBaseScales(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BGSCharacterMorph_BoneBaseScales(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BoneBaseScales(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BGSCharacterMorph_BoneBaseScales

// @f4 0x1406110a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Slider_BSTScatterTableHeapAllocator {
// The hash table this insert walks; the bucket block sits at 0x20.  src: reasoned name
typedef struct
{
    char pad00[0x20];
    void* field20;   // 0x20
} HashTable;

extern "C" void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t seed);
extern "C" bool BSTScatterTableKernel_SetAt_BGSCharacterMorph_Slider_NoOpPreviousValueFunctor(HashTable* table, void* field20, uint32_t hash,
                             uint32_t* key, void* value, void* out);
extern "C" void BSTScatterTableBase_Rehash_Slider(HashTable* table);

// Inserts one keyed entry, growing the table until the insert reports success.
// src: reasoned name
void AddEntry(HashTable* table, uint32_t* aKey, void* aValue)
{
    // An eight-byte slot the hash function writes its 32-bit hash into.
    double hashSlot;
    BSCRC32_GenerateCRC_2((uint32_t*)&hashSlot, *aKey, 0);
    uint32_t hash = *(uint32_t*)&hashSlot;

    uint32_t result;
    while (!BSTScatterTableKernel_SetAt_BGSCharacterMorph_Slider_NoOpPreviousValueFunctor(table, table->field20, hash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_Slider(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSCharacterMorph_Slider_BSTScatterTableHeapAllocator

// @f4 0x140611130  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESRace_IDLE_CHATTER_VALUE_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESRace(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESRace_IDLE_CHATTER_VALUE_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESRace_IDLE_CHATTER_VALUE_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESRace(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESRace_IDLE_CHATTER_VALUE_BSTScatterTableHeapAllocator

// @f4 0x1406111c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESRace_2 {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_SetAt_TESRace(void* self, void* table, uint32_t hash, const void* key, const void* value, void* result);
extern "C" void BSTScatterTableBase_Rehash_BONE_MODIFIER_MIN_MAX(void* self);

// The hash table this insert walks; the bucket block sits at 0x20.  src: reasoned name
struct InsertTable {
    char pad00[0x20];
    void* buckets;  // 0x20
};

// Inserts one key/value pair, growing the table until the insert succeeds.  src: reasoned name
void InsertTable_Insert(InsertTable* self, const uint64_t* aKey, const void* aValue)
{
    uint32_t result;

    // An eight-byte slot the hash function writes its 32-bit hash into.
    double hashSlot;
    BSCRC32_GenerateCRC_uint64((uint32_t*)&hashSlot, *aKey, 0);
    uint32_t hash = *(uint32_t*)&hashSlot;

    while (!BSTScatterTableKernel_SetAt_TESRace(self, self->buckets, hash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BONE_MODIFIER_MIN_MAX(self);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESRace_2

// @f4 0x140611250  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BGSCharacterMorph_BoneBaseScales {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_BoneBaseScales_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BoneBaseScales(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BGSCharacterMorph_BoneBaseScales(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSCharacterMorph_BoneBaseScales_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BoneBaseScales(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BGSCharacterMorph_BoneBaseScales

// @f4 0x140611790  shared/tesforms/character/TESRace.h:783
namespace ns_TESRace_SetNeckFatAdjustmentScales {
// src: PC_PDB_2019 0x140611790
extern "C" void MemoryManager_UpdateInitState(void* buffer, void* fence);
extern "C" void* MemoryManager_Allocate(void* buffer, uint64_t size, uint32_t align, bool zero);
extern "C" void* TESRace_FaceRelatedData_ctor(void* self);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;

struct FaceData { uint8_t pad[0x50]; float a, b, c; };
    struct TESRace { uint8_t pad[0x698]; FaceData* slots[2];
    void SetNeckFatAdjustmentScales(int32_t sex, const NiPoint3& scales);
};

void TESRace::SetNeckFatAdjustmentScales(int32_t aeSex, const NiPoint3& arkScales)
{
    FaceData* d = slots[aeSex];
    if (!d) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x68, 0, false);
        d = mem ? (FaceData*)TESRace_FaceRelatedData_ctor(mem) : nullptr;
        { FaceData** slot = &slots[aeSex]; *slot = d; }
    }
    d->a = arkScales.x;
    d->b = arkScales.y;
    d->c = arkScales.z;
}
}   // namespace ns_TESRace_SetNeckFatAdjustmentScales

// @f4 0x1429d7950  shared/tesforms/character/TESRace.cpp:194
namespace ns_init_TESRace_AllIdleChatterMinMaxMap {
extern uint8_t atexit_TESRace_AllIdleChatterMinMaxMap;
void* atexit_atonexit(void*);

void* init_TESRace_AllIdleChatterMinMaxMap(void) {
    return atexit_atonexit(&atexit_TESRace_AllIdleChatterMinMaxMap);
}
}   // namespace ns_init_TESRace_AllIdleChatterMinMaxMap

// @f4 0x1429d7960  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESRace {
struct RegistrySlot
{
    void* entry;
    uint64_t state;
};

extern RegistrySlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESRace();
void atexit_atonexit(void (*cleanup)());

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESRace()
{
    int32_t remaining = 0x1fffff;
    RegistrySlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        slot->entry = 0;
        ++slot;
    } while (--remaining >= 0);

    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESRace);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESRace

// @f4 0x1429d7990  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESRace(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d79a0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRace;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRace(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRace);
}

// @f4 0x1429d79b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRace {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRace;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRace(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRace);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRace

// @f4 0x1429d79c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESRace {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESRace;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESRace(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESRace);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESRace

// @f4 0x1429d79d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESRace {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESRace;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESRace(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESRace);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESRace

// @f4 0x1429d79e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESRace {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESRace;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESRace(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESRace);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESRace

// @f4 0x1429d79f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRace {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRace;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRace(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRace);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRace

// @f4 0x1429d7a00  shared/tesforms/character/TESRace.cpp:191
namespace ns_init_TESRace_strUnknownBipedObjectName {
class BSFixedString;

extern BSFixedString TESRace_strUnknownBipedObjectName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESRace_strUnknownBipedObjectName();
extern int atexit_atonexit(void (*cleanup)());

void init_TESRace_strUnknownBipedObjectName()
{
    BSFixedString_ctor_char(&TESRace_strUnknownBipedObjectName, "Unnamed");
    atexit_atonexit(atexit_TESRace_strUnknownBipedObjectName);
}
}   // namespace ns_init_TESRace_strUnknownBipedObjectName

// @f4 0x1429d7a30  shared/tesforms/character/TESRace.cpp:99
namespace ns_init_ActorTypeCreatureDLC03_DO {
extern unsigned char ActorTypeCreatureDLC03_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActorTypeCreatureDLC03_DO();

void init_ActorTypeCreatureDLC03_DO()
{
    BGSDefaultObject_ctor(ActorTypeCreatureDLC03_DO, "ActorTypeCreatureDLC03_DO", 4, "Keyword - DLC03 Creature");
    atexit_atonexit(atexit_ActorTypeCreatureDLC03_DO);
}
}   // namespace ns_init_ActorTypeCreatureDLC03_DO

// @f4 0x1429d7a70  shared/tesforms/character/TESRace.cpp:100
namespace ns_init_ActorTypeCreatureNukaWorld_DO {
extern unsigned char ActorTypeCreatureNukaWorld_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActorTypeCreatureNukaWorld_DO();

void init_ActorTypeCreatureNukaWorld_DO()
{
    BGSDefaultObject_ctor(ActorTypeCreatureNukaWorld_DO, "ActorTypeCreatureNukaWorld_DO", 4, "Keyword - Nuka-World Creature");
    atexit_atonexit(atexit_ActorTypeCreatureNukaWorld_DO);
}
}   // namespace ns_init_ActorTypeCreatureNukaWorld_DO
