// Functions of game/ai/ViewCaster in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSReadWriteLock.h"
#include "NiPointer.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "hkAabb16.h"
#include <intrin.h>
#include <emmintrin.h>
#include <float.h>
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "types/TBO_InstanceData.h"

// @f4 0x1409de450  game/ai/ViewCaster.cpp:267
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// Stand-in type, member and helper names are ours unless identified by the PDB, shared headers or cited sources.
typedef NiPoint3 Point;
struct hknpBSWorld;
class bhkWorld {
  public:
    uint64_t unk0, unk8, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    hknpBSWorld* world;
};

// Q14: Use the shared handle storage directly and construct Handle at each conversion.
typedef BSUntypedPointerHandle<21, 5> ReferenceHandle;
// NiAVObject: parent and flags at their PDB offsets
struct Node {
    uint64_t unk0, unk8, unk10, unk18, unk20;
    Node* parent;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88;
    uint64_t unk90, unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8, unke0, unke8;
    uint64_t unkf0, unkf8, unk100;
    uint32_t flags;
};
struct Reference;
// Q14: unnamed slots keep the named virtuals at their table positions
class Actor {
  public:
    virtual ~Actor();
    virtual void unknown_vfunc_001();
    virtual void unknown_vfunc_002();
    virtual void unknown_vfunc_003();
    virtual void unknown_vfunc_004();
    virtual void unknown_vfunc_005();
    virtual void unknown_vfunc_006();
    virtual void unknown_vfunc_007();
    virtual void unknown_vfunc_008();
    virtual void unknown_vfunc_009();
    virtual void unknown_vfunc_010();
    virtual void unknown_vfunc_011();
    virtual void unknown_vfunc_012();
    virtual void unknown_vfunc_013();
    virtual void unknown_vfunc_014();
    virtual void unknown_vfunc_015();
    virtual void unknown_vfunc_016();
    virtual void unknown_vfunc_017();
    virtual void unknown_vfunc_018();
    virtual void unknown_vfunc_019();
    virtual void unknown_vfunc_020();
    virtual void unknown_vfunc_021();
    virtual void unknown_vfunc_022();
    virtual void unknown_vfunc_023();
    virtual void unknown_vfunc_024();
    virtual void unknown_vfunc_025();
    virtual void unknown_vfunc_026();
    virtual void unknown_vfunc_027();
    virtual void unknown_vfunc_028();
    virtual void unknown_vfunc_029();
    virtual void unknown_vfunc_030();
    virtual void unknown_vfunc_031();
    virtual void unknown_vfunc_032();
    virtual void unknown_vfunc_033();
    virtual void unknown_vfunc_034();
    virtual void unknown_vfunc_035();
    virtual void unknown_vfunc_036();
    virtual void unknown_vfunc_037();
    virtual void unknown_vfunc_038();
    virtual void unknown_vfunc_039();
    virtual void unknown_vfunc_040();
    virtual void unknown_vfunc_041();
    virtual void unknown_vfunc_042();
    virtual void unknown_vfunc_043();
    virtual void unknown_vfunc_044();
    virtual void unknown_vfunc_045();
    virtual void unknown_vfunc_046();
    virtual void unknown_vfunc_047();
    virtual void unknown_vfunc_048();
    virtual void unknown_vfunc_049();
    virtual void unknown_vfunc_050();
    virtual void unknown_vfunc_051();
    virtual void unknown_vfunc_052();
    virtual void unknown_vfunc_053();
    virtual void unknown_vfunc_054();
    virtual void unknown_vfunc_055();
    virtual void unknown_vfunc_056();
    virtual void unknown_vfunc_057();
    virtual void unknown_vfunc_058();
    virtual void unknown_vfunc_059();
    virtual void unknown_vfunc_060();
    virtual void unknown_vfunc_061();
    virtual void unknown_vfunc_062();
    virtual void unknown_vfunc_063();
    virtual void unknown_vfunc_064();
    virtual void unknown_vfunc_065();
    virtual void unknown_vfunc_066();
    virtual void unknown_vfunc_067();
    virtual void unknown_vfunc_068();
    virtual void unknown_vfunc_069();
    virtual void unknown_vfunc_070();
    virtual void unknown_vfunc_071();
    virtual void unknown_vfunc_072();
    virtual void unknown_vfunc_073();
    virtual void unknown_vfunc_074();
    virtual void unknown_vfunc_075();
    virtual void unknown_vfunc_076();
    virtual void unknown_vfunc_077();
    virtual void unknown_vfunc_078();
    virtual void unknown_vfunc_079();
    virtual void unknown_vfunc_080();
    virtual void unknown_vfunc_081();
    virtual void unknown_vfunc_082();
    virtual void unknown_vfunc_083();
    virtual void unknown_vfunc_084();
    virtual void unknown_vfunc_085();
    virtual void unknown_vfunc_086();
    virtual void unknown_vfunc_087();
    virtual void unknown_vfunc_088();
    virtual void unknown_vfunc_089();
    virtual void unknown_vfunc_090();
    virtual void unknown_vfunc_091();
    virtual void unknown_vfunc_092();
    virtual void unknown_vfunc_093();
    virtual void unknown_vfunc_094();
    virtual void unknown_vfunc_095();
    virtual void unknown_vfunc_096();
    virtual void unknown_vfunc_097();
    virtual void unknown_vfunc_098();
    virtual void unknown_vfunc_099();
    virtual void unknown_vfunc_100();
    virtual void unknown_vfunc_101();
    virtual void unknown_vfunc_102();
    virtual void unknown_vfunc_103();
    virtual void unknown_vfunc_104();
    virtual void unknown_vfunc_105();
    virtual void unknown_vfunc_106();
    virtual void unknown_vfunc_107();
    virtual void unknown_vfunc_108();
    virtual void unknown_vfunc_109();
    virtual void unknown_vfunc_110();
    virtual void unknown_vfunc_111();
    virtual void unknown_vfunc_112();
    virtual void unknown_vfunc_113();
    virtual void unknown_vfunc_114();
    virtual void unknown_vfunc_115();
    virtual void unknown_vfunc_116();
    virtual void unknown_vfunc_117();
    virtual void unknown_vfunc_118();
    virtual void unknown_vfunc_119();
    virtual void unknown_vfunc_120();
    virtual void unknown_vfunc_121();
    virtual void unknown_vfunc_122();
    virtual void unknown_vfunc_123();
    virtual void unknown_vfunc_124();
    virtual void unknown_vfunc_125();
    virtual void unknown_vfunc_126();
    virtual void unknown_vfunc_127();
    virtual void unknown_vfunc_128();
    virtual void unknown_vfunc_129();
    virtual void unknown_vfunc_130();
    virtual void unknown_vfunc_131();
    virtual void unknown_vfunc_132();
    virtual void unknown_vfunc_133();
    virtual void unknown_vfunc_134();
    virtual void unknown_vfunc_135();
    virtual void unknown_vfunc_136();
    virtual void unknown_vfunc_137();
    virtual void unknown_vfunc_138();
    virtual void unknown_vfunc_139();
    virtual Node* Get3D() const;
    virtual void unknown_vfunc_141();
    virtual void unknown_vfunc_142();
    virtual void unknown_vfunc_143();
    virtual void unknown_vfunc_144();
    virtual void unknown_vfunc_145();
    virtual void unknown_vfunc_146();
    virtual void unknown_vfunc_147();
    virtual void unknown_vfunc_148();
    virtual void unknown_vfunc_149();
    virtual void unknown_vfunc_150();
    virtual void unknown_vfunc_151();
    virtual void unknown_vfunc_152();
    virtual void unknown_vfunc_153();
    virtual void unknown_vfunc_154();
    virtual void unknown_vfunc_155();
    virtual void unknown_vfunc_156();
    virtual void unknown_vfunc_157();
    virtual void unknown_vfunc_158();
    virtual void unknown_vfunc_159();
    virtual void unknown_vfunc_160();
    virtual void unknown_vfunc_161();
    virtual void unknown_vfunc_162();
    virtual void unknown_vfunc_163();
    virtual void unknown_vfunc_164();
    virtual void unknown_vfunc_165();
    virtual void unknown_vfunc_166();
    virtual void unknown_vfunc_167();
    virtual void unknown_vfunc_168();
    virtual void unknown_vfunc_169();
    virtual void unknown_vfunc_170();
    virtual void unknown_vfunc_171();
    virtual void unknown_vfunc_172();
    virtual void unknown_vfunc_173();
    virtual void unknown_vfunc_174();
    virtual void unknown_vfunc_175();
    virtual void unknown_vfunc_176();
    virtual void unknown_vfunc_177();
    virtual void unknown_vfunc_178();
    virtual void unknown_vfunc_179();
    virtual void unknown_vfunc_180();
    virtual void unknown_vfunc_181();
    virtual void unknown_vfunc_182();
    virtual void unknown_vfunc_183();
    virtual void unknown_vfunc_184();
    virtual void unknown_vfunc_185();
    virtual void unknown_vfunc_186();
    virtual void unknown_vfunc_187();
    virtual void unknown_vfunc_188();
    virtual void unknown_vfunc_189();
    virtual void unknown_vfunc_190();
    virtual void unknown_vfunc_191();
    virtual bool IsDead(bool abNotEssential) const;
};
class TESObjectREFR {
  public:
    virtual ~TESObjectREFR();
    virtual bool HasKeyword(const void* apKeyword, const TBO_InstanceData* apInstance) const;
};
// Q14: unnamed slots keep the named virtual at its table position
class ActorStateBase {
  public:
    virtual ~ActorStateBase();
    virtual void unknown_vfunc_001();
    virtual void unknown_vfunc_002();
    virtual void unknown_vfunc_003();
    virtual void unknown_vfunc_004();
    virtual void unknown_vfunc_005();
    virtual void unknown_vfunc_006();
    virtual void unknown_vfunc_007();
    virtual void unknown_vfunc_008();
    virtual void unknown_vfunc_009();
    virtual void unknown_vfunc_010();
    virtual void unknown_vfunc_011();
    virtual void unknown_vfunc_012();
    virtual void unknown_vfunc_013();
    virtual void unknown_vfunc_014();
    virtual void unknown_vfunc_015();
    virtual void unknown_vfunc_016();
    virtual void unknown_vfunc_017();
    virtual void unknown_vfunc_018();
    virtual void unknown_vfunc_019();
    virtual void unknown_vfunc_020();
    virtual void unknown_vfunc_021();
    virtual void unknown_vfunc_022();
    virtual void unknown_vfunc_023();
    virtual void unknown_vfunc_024();
    virtual void unknown_vfunc_025();
    virtual void unknown_vfunc_026();
    virtual void unknown_vfunc_027();
    virtual void unknown_vfunc_028();
    virtual void unknown_vfunc_029();
    virtual void unknown_vfunc_030();
    virtual void unknown_vfunc_031();
    virtual void unknown_vfunc_032();
    virtual void unknown_vfunc_033();
    virtual void unknown_vfunc_034();
    virtual void unknown_vfunc_035();
    virtual int GetLifeState() const;
};
struct ActorState : ActorStateBase {
    uint32_t movementFlags, weaponFlags;
};

// TESRace, read at +0x1ac
struct Race {
    uint64_t unk0, unk8, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0;
    uint32_t unk1a8;
    unsigned unk1ac;
};
struct Reference : Actor {
    uint64_t sourceFiles;
    uint32_t formFlags, formID;
    uint16_t inGameFormFlags;
    uint8_t formType, unk1b;
    uint32_t unk1c;
    BSHandleRefObject handleRef;
    uint64_t unk30, unk38, unk40, unk48;
    TESObjectREFR keywords;
    uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0;
    void* parentCell;
    NiPoint3 angle;
    float angleW;
    NiPoint3 location;
    float locationW;
    Reference* base;
    uint64_t unke8;
    void* loadedData;
    void* inventoryList;
    void* extraList;
    uint16_t refScale;
    uint8_t modelState;
    bool predestroyed;
    uint32_t unk10c;
    uint64_t unk110, unk118, unk120;
    ActorState state;
    uint64_t unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190;
    uint64_t unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    uint64_t unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250;
    uint64_t unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0;
    uint64_t unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310;
    uint64_t unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    uint64_t unk378, unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0;
    uint64_t unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410;
    Race* race;
    uint64_t unk420, unk428, unk430;
    uint32_t unk438;
    uint32_t actorFlags;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498;
    uint64_t unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548, unk550, unk558;
    uint64_t unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8;
    uint64_t unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608, unk610, unk618;
    uint64_t unk620, unk628, unk630, unk638, unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8, unk6c0, unk6c8, unk6d0, unk6d8;
    uint64_t unk6e0, unk6e8, unk6f0, unk6f8, unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778, unk780, unk788, unk790, unk798;
    uint64_t unk7a0, unk7a8, unk7b0, unk7b8, unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838, unk840, unk848, unk850, unk858;
    uint64_t unk860, unk868, unk870, unk878, unk880, unk888, unk890, unk898, unk8a0, unk8a8, unk8b0, unk8b8;
    uint64_t unk8c0, unk8c8, unk8d0, unk8d8, unk8e0, unk8e8, unk8f0, unk8f8, unk900, unk908, unk910, unk918;
    uint64_t unk920, unk928, unk930, unk938, unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9a0, unk9a8, unk9b0, unk9b8, unk9c0, unk9c8, unk9d0, unk9d8;
    uint64_t unk9e0, unk9e8, unk9f0, unk9f8, unka00, unka08, unka10, unka18, unka20, unka28, unka30, unka38;
    uint64_t unka40, unka48, unka50, unka58, unka60, unka68, unka70, unka78, unka80, unka88, unka90, unka98;
    uint64_t unkaa0, unkaa8, unkab0, unkab8, unkac0, unkac8, unkad0, unkad8, unkae0, unkae8, unkaf0, unkaf8;
    uint64_t unkb00, unkb08, unkb10, unkb18, unkb20, unkb28, unkb30, unkb38, unkb40, unkb48, unkb50, unkb58;
    uint64_t unkb60, unkb68, unkb70, unkb78, unkb80, unkb88;
    float cameraHeight;
    uint32_t unkb94;
    uint64_t unkb98, unkba0, unkba8, unkbb0, unkbb8, unkbc0, unkbc8, unkbd0, unkbd8, unkbe0, unkbe8, unkbf0;
    uint64_t unkbf8, unkc00, unkc08, unkc10, unkc18, unkc20, unkc28, unkc30, unkc38, unkc40, unkc48, unkc50;
    uint64_t unkc58, unkc60, unkc68, unkc70, unkc78, unkc80, unkc88, unkc90, unkc98, unkca0, unkca8, unkcb0;
    uint64_t unkcb8, unkcc0, unkcc8;
    uint32_t unkcd0;
    float activationRange;
    // Q14: keyword test through the reference, as an inline member
    bool HasKeyword(const void* apKeyword) const { return keywords.HasKeyword(apKeyword, 0); }
    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }
    bool HasUnk43cTopBit() const { return (actorFlags >> 31) & 1; }
};
// Q14: the actor cast on a reference known to be non-null
inline Reference* ActorCast(Reference* ref) {
    return ref->formType == 0x41 ? ref : 0;
}
typedef TBO_InstanceData Instance;
// Q14: the instance release written as the owning object's destructor
struct ObjectInstance {
    void* base;
    Instance* data;
    ~ObjectInstance() {
        Instance* instanceData = data;
        if (instanceData && !instanceData->DecRef())
            delete instanceData;
    }
};
struct BodyOwner {
    uint64_t unk0, unk8;
    Node* node;
    Node* GetSceneObject() const { return node; }
};
struct hknpShape;
struct CFilter {
    CFilter() {}
    CFilter(unsigned aeLayer, unsigned aiGroup, unsigned aePart) { filter = aeLayer | (aiGroup << 16) | (aePart << 8); }
    unsigned GetCollisionGroup() const { return filter >> 16; }
    int GetCollisionLayer() const { return filter & 127; }
    unsigned filter;
};
struct hknpBodyId {
    bool isValid() const { return value != 0x7fffffff; }
    bool operator!=(const hknpBodyId& other) const { return value != other.value; }
    unsigned value;
};
// src: PC_PDB_2019 hknpBody. The user data holds the body owner here.
struct hknpBody {
    hkTransformf transform;
    uint32_t flags, filter;
    hknpShape* m_shape;
    hkAabb16 aabb;
    hknpBodyId id, nextAttachedBodyId;
    uint32_t motionId, broadPhaseId;
    uint16_t m_materialId;
    uint8_t qualityId, timAngle;
    uint16_t maxTimDistance, maxContactDistance;
    uint32_t m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf radiusOfComCenteredBoundingSphere;
    uint8_t spuFlags, shapeSizeDiv16;
    hkPackedUnitVector<4> motionToBodyRotation;
    BodyOwner* m_userData;
};
void hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);
class BodyReadAccess {
  public:
    explicit __forceinline BodyReadAccess(uintptr_t& check) : lock(check) { hknpThreadSafetyCheck_acquireReadAccess(&lock); }
    __forceinline ~BodyReadAccess() { hknpThreadSafetyCheck_releaseReadAccess(&lock); }

  private:
    uintptr_t& lock;
};
struct hknpBSWorld {
    uint64_t unk0, unk8, unk10, unk18;
    hknpBody* m_bodyManager_m_bodies_m_data;
    uint64_t unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8, unke0;
    uint64_t unke8, unkf0, unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140;
    uint64_t unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0;
    uint64_t unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200;
    uint64_t unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260;
    uint64_t unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0;
    uint64_t unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320;
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378, unk380;
    uint64_t unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0;
    uint64_t unk3e8, unk3f0, unk3f8, unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438, unk440;
    uint64_t unk448, unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4a0;
    uint64_t unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500;
    uint64_t unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548, unk550, unk558, unk560;
    uint64_t unk568, unk570, unk578, unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0;
    uint64_t unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608, unk610, unk618, unk620;
    uint64_t unk628, unk630, unk638, unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680;
    uint64_t unk688;
    uintptr_t bodyLock;
    __forceinline hknpBody& GetBody(hknpBodyId id) {
        BodyReadAccess access(bodyLock);
        return m_bodyManager_m_bodies_m_data[int(id.value)];
    }
};
inline Node* GetBodyNode(const hknpBody* body) {
    return body->m_userData ? body->m_userData->GetSceneObject() : 0;
}
// TESCameraState: camera, reference count and id at their PDB offsets
struct CameraState {
    virtual ~CameraState();
    void* unk08;
    long refs;
    uint32_t unk14;
    void* camera;
    unsigned id;
    uint32_t unk24;
    uint64_t unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8, unke0;
    uint32_t unke8;
    float zoom;
};
class CameraStatePtr {
  public:
    CameraStatePtr(CameraState* p = 0) : ptr(p) {
        if (ptr)
            _InterlockedIncrement(&ptr->refs);
    }
    CameraStatePtr(const CameraStatePtr& other) : ptr(other.ptr) {
        CameraState* p = other.ptr;
        if (p)
            _InterlockedIncrement(&p->refs);
    }
    ~CameraStatePtr() {
        CameraState* p = ptr;
        if (p && !_InterlockedDecrement(&p->refs))
            delete p;
    }

    CameraState* get() const { return ptr; }
    operator bool() const { return ptr != 0; }
    CameraState* operator->() const { return ptr; }

  private:
    CameraState* ptr;
};
// PlayerCamera (TESCamera): the current state at +0x28 and fCollisionDistPercent at +0x180
struct Camera {
    uint64_t unk00;
    void* rotationInput;
    uint64_t unk10;
    uint32_t unk18;
    float zoomInput;
    void* cameraRoot;
    CameraStatePtr state;
    bool enabled;
    uint32_t unk34;
    uint64_t unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;
    uint64_t unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0;
    uint64_t unkf8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150;
    uint64_t unk158, unk160, unk168, unk170, unk178;
    float collisionDistPercent;
};
// NiAVObject of the camera's player node: local translation at +0x60
struct CameraNode {
    uint64_t unk0, unk8, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    NiPoint3 localTranslate;
};
struct CameraTarget {
    uint64_t unk0, unk8;
    uint32_t unk10;
    ReferenceHandle handle;
    uint64_t unk18, unk20, unk28, unk30, unk38, unk40;
    uint32_t unk48;
    bool active;
    // Q14: Inline the active camera target test.
    bool IsTarget(const ReferenceHandle& ref) const { return active && handle == ref; }
};
struct FocusManager {
    uint64_t unk0, unk8, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned current;
};
struct PickResult {
    ReferenceHandle target, actor, grab, locked;
    Node* hitNode;
    Node* root;
    unsigned collisionInfo;
};
struct PublishedResult {
    PickResult CurrentVCData;
    bool PlayerShouldActivate;
    struct OptionalLifeState {
        unsigned state;
        bool present;
    } eActorLifeState;
};

class ViewCaster {
  public:
    void UpdatePickRef(bhkWorld* apWorld, const NiPoint3& arOrigin, const NiPoint3& arDirection,
                       unsigned int aCollisionGroup);

    uint64_t unk0, unk8, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    NiPoint3 collisionPoint;
    bool updated;
    BSReadWriteLock lock;
    uint64_t unk68;
    struct Sphere* sphere;
};
typedef ViewCaster PickData;
struct Sphere {
    uint64_t unk0, unk8;
    uint32_t unk10;
    float radius;
    void SetConvexRadius(float afRadius) { radius = afRadius; }
};
struct CellManager {
    uint64_t unk0, unk8, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    void* interior;
};
extern Reference* pPlayer_2;
extern Camera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern CameraTarget* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern FocusManager* BSTSingletonSDMBase_pinstanceS_VATS;
extern CellManager* tes_2;
extern void* WorkShopObject_DO_pForm;
extern ReferenceHandle BSUntypedPointerHandle_21_5_hNull;
extern uint32_t hknpBSCustomCollisionFilter_QueryFilterValueSC, hkMonitorStream_m_instance;
extern int iMaxViewCasterPicksHavok_uValue_str, iMaxViewCasterPicksFuzzy_uValue_str;
extern bool bApplyCameraNodeAnimations_G_uValue_str, bUseFuzzyPicking_uValue_str;
extern float fCommandActivatePickRadius_G_uValue_str, fCommandRequestPickDistance_uValue_str, fActivatePickRadius_G_uValue_str, fActivatePickLength_G_uValue_str, f3rdPersonCameraBoneHeightMult_G_uValue_str, real_3f800000, f3rdPersonCameraPickBoost_G_uValue_str,
    fVanityModeMaxDist_G_uValue_str, fVanityModeMinDist_G_uValue_str, fLargeActivatePickLength_G_uValue_str;
extern const float fHk2BSScaleSC_ViewCaster;                        // fHk2BSScaleSC
static const float fBS2HkScaleSC_ViewCaster = 1.0f / fHk2BSScaleSC_ViewCaster; // fBS2HkScaleSC
extern const float real_3a83126f;
extern __m128 xmm_3f8000003f8000003f8000003f800000, g_vectorfConstants_29_m128_f32_0;
extern __declspec(thread) int etMemContextS;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
struct HitBody {
    hknpBodyId id;
    unsigned short material;
    unsigned shapeKey;
    CFilter filter;
    uintptr_t userData;
};
struct HitData {
    hkVector4f position;
    __m128 normal;
    float fraction;

    HitBody queryBody, body;
    // Q14: clear query type and hit result together.
    uint64_t queryFlags;
};
struct hknpCollisionResult : HitData {
    __forceinline hknpCollisionResult() {
        queryFlags = 0;
        position.m_quad = _mm_setzero_ps();
        normal = _mm_setzero_ps();
        fraction = 3.40282e38f;
        queryBody.id.value = 0x7fffffff;
        queryBody.shapeKey = ~0u;
        queryBody.material = 0xffff;
        queryBody.filter.filter = 0;
        queryBody.userData = 0;
        body.id.value = 0x7fffffff;
        body.shapeKey = ~0u;
        body.material = 0xffff;
        body.filter.filter = 0;
        body.userData = 0;
    }
};
extern __m128 g_vectorfConstants_34_m128_f32_0;
// Q14: Use the inline array and direct accessors for hit count, presence and data.
class hknpAllHitsCollector : public hkBaseObject {
  public:
    virtual ~hknpAllHitsCollector() { Reset(); }
    void sortHits();
    virtual void OnQuery();
    virtual void ResetHits();
    virtual void AddHit(const hknpCollisionResult&);
    virtual bool HasHits() const;
    virtual int GetNumHits() const;
    virtual const hknpCollisionResult* GetHits() const;
    unsigned hints;
    __m128 threshold;
    int getNumHits() const { return hits.getSize(); }
    bool hasHit() const { return getNumHits() != 0; }
    const hknpCollisionResult* getHits() const { return hits.begin(); }
    hkInplaceArray<hknpCollisionResult, 10> hits;
    __forceinline hknpAllHitsCollector() : hints(0) { Reset(); }
    __forceinline void Reset() {
        threshold = g_vectorfConstants_34_m128_f32_0;
        hits.clear();
    }
};
typedef hkReferencedObject HavokRef;
struct Query {
    uintptr_t userData;
    unsigned short material;
    unsigned filter;
    void* shape;
    unsigned char flags;
    __m128 start, direction, inverse;
    unsigned rayFlags;
    HitData closest;
    HavokRef* retained;
    uint64_t layers;
    hknpAllHitsCollector* collector;
    unsigned mode;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;
    ~Query();
};

class hknpBSCustomCollisionFilter : public hkReferencedObject {
  public:
    hknpBSCustomCollisionFilter() : type(4), inverted(false) {}
    virtual bool IsCollisionEnabled();
    unsigned char type;
    uint64_t layerMask;
    CFilter group;
    bool inverted;
};

struct FilterData {
    __forceinline FilterData() : material(0xffff), layer(0), userData(0) {}
    uint16_t material;
    unsigned layer;
    uintptr_t userData;
};
struct CollisionQuery {
    // Q14: the filter is cleared in the body, after the filter data's constructor
    __forceinline CollisionQuery() {
        filter = 0;
        levelOfDetail = 0;
    }
    hknpBSCustomCollisionFilter* filter;
    FilterData filterData;
    unsigned char levelOfDetail;
};
// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl (setEndPoints), as an inline helper on the kit's data-only hkcdRay
__forceinline void SetRayEndPoints(hkcdRay& ray, const hkVector4f& start, const hkVector4f& end) {
    hkVector4f delta;
    delta.setSub(end, start);
    hkVector4f dir;
    dir.setXYZ_W(delta, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    dir.zeroIfTrue(dir.equalZero());
    hkVector4f inv;
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray.m_direction = dir;
    ray.m_invDirection = inv;
    ray.m_origin = start;
}
struct ShapeCast : CollisionQuery {
    __forceinline ShapeCast(Sphere* apShape, const hkVector4f& start, const hkVector4f& end)
        : shape(apShape), accuracy(real_3a83126f), context(0) {
        startTolerance = 0;
        hitTolerance = 0;
        SetRayEndPoints(ray, start, end);
    }
    Sphere* shape;
    hkcdRay ray;
    float accuracy;
    float startTolerance, hitTolerance;
    void* context;
};

class hknpClosestHitCollector {
  public:
    virtual void Destroy();
    virtual void OnQuery();
    virtual void ResetHits();
    virtual void AddHit(const hknpCollisionResult&);
    __forceinline hknpClosestHitCollector() : hints(0), found(false) { threshold = g_vectorfConstants_34_m128_f32_0; }
    unsigned hints;
    __m128 threshold;
    hknpCollisionResult hit;
    bool found;
};
struct Ray : CollisionQuery {
    __forceinline Ray(const hkVector4f& start, const hkVector4f& end) : rayFlags(0) {
        SetRayEndPoints(ray, start, end);
    }
    hkcdRay ray;
    unsigned rayFlags;
};
struct QuerySpace {
    __forceinline explicit QuerySpace(HavokRef* aTriangle)
        : dispatcher(0), tagCodec(0), shape(0), triangle(aTriangle), local(1) {}
    __forceinline ~QuerySpace() {
        if (!local) {
            shape->removeReference();
            triangle->removeReference();
        }
    }
    void* dispatcher;
    void* tagCodec;
    HavokRef* shape;
    HavokRef* triangle;
    int local;
};
struct hknpShapeKeyPath {
    __forceinline hknpShapeKeyPath() : key(~0u), keySize(0) {}
    unsigned key, keySize;
};
struct ShapeInfo {
    __forceinline ShapeInfo() {
        body = 0;
        rootShape = 0;
        parentShape = 0;
        shapeToWorld = 0;
        shapeKeyMask = 0;
        shapeIsScaled = 0;
        shapeScaleMode = 0;
        shapeConvexRadius = 0;
        shapeScale = xmm_3f8000003f8000003f8000003f800000;
        shapeScaleOffset = _mm_setzero_ps();
    }
    const hknpBody* body;
    const void* rootShape;
    const void* parentShape;
    hknpShapeKeyPath shapeKeyPath;
    const hkTransformf* shapeToWorld;
    const void* shapeKeyMask;
    float shapeConvexRadius;
    unsigned shapeIsScaled, shapeScaleMode;
    __m128 shapeScale, shapeScaleOffset;
};

struct hknpShape {
    struct Methods {
        void *slot00, *slot01, *slot02, *slot03, *slot04, *slot05, *slot06, *slot07, *slot08, *slot09, *slot10, *slot11,
            *slot12, *slot13, *slot14, *slot15, *slot16, *slot17, *slot18, *slot19, *slot20, *slot21;
        void (*CastRay)(hknpShape*, QuerySpace*, Ray*, FilterData*, ShapeInfo*, hknpClosestHitCollector*);
    }* methods;
};
extern char str_Et[];
struct TraceRecord {
    const char* text;
    unsigned ticks;
};
struct Monitor {
    void* start;
    TraceRecord* current;
    void* capacity;
    TraceRecord* end;
    __forceinline void Mark(const char* label) {
        if (current < end) {
            TraceRecord* record = current;
            record->text = label;
            record->ticks = (unsigned)__rdtsc();
            current = record + 1;
        }
    }
};
void hknpBSWorld_markForWrite(hknpBSWorld*);
void hknpBSWorld_markForRead(hknpBSWorld*);
void hknpBSWorld_unmarkForRead(hknpBSWorld*);
void hknpBSWorld_unmarkForWrite(hknpBSWorld*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void* PlayerCharacter_GetActorDoingPlayerCommand(Reference*);
CameraNode* PlayerCamera_GetCameraNode(Camera*);
void hknpWorld_castShape(hknpBSWorld*, ShapeCast*, const void*, hknpAllHitsCollector*, void*);
Reference* TESObjectREFR_FindReferenceFor3D(Node*);
bool ViewCaster_IsCameraLookingAtTeammate(PickData*, Reference*);
void BGSObjectInstance_ctor_TESForm(ObjectInstance*, Reference*, Instance*);
bool BGSEntryPoint_HandleEntryPoint(int, Reference*, ...);
void* InteractionUtils_GetPassengerMountKeyword();
void hkVector4f_setTransformedInversePos_hkTransformf(__m128*, hknpBody*, const __m128*);
void* bhkNPCollisionObject_Getbhk_hknpBody(hknpBody*);
bool bhkNPCollisionObject_IsTrigger(void*);
struct QueryTriangle {
    __m128 unk00, unk10, unk20, unk30, unk40, unk50, unk60, unk70, unk80, unk90, unka0, unkb0, unkc0, unkd0, unke0;
};
void hknpInplaceTriangleShape_ctor(QueryTriangle*, float);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ReferenceHandle*, Reference*);
struct ProcessInfo {
    uint64_t unk0, unk8, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378;
    int state;
};
ProcessInfo* Actor_GetCharController(Reference*);
void bhkPickData_ctor_hkVector4f(Query*, CFilter, const hkVector4f&, const hkVector4f&);
void bhkWorld_PickObject(bhkWorld*, Query*);
Node* bhkPickData_GetNiAVObject_hknpRayCastQueryResult(Query*, const hknpCollisionResult*);
void bhkPickData_dtor(Query*);
inline Query::~Query() {
    bhkPickData_dtor(this);
}
bool ViewCaster_IsActivatable(PickData*, Reference*);
bool IsPreferrablePickTarget(Reference*, Reference*);
void PlayerCharacter_GetAutoAimActor(Reference*, NiPointer<Reference>*);
bool PlayerCharacter_CanActivateAtADistance(Reference*, Reference*);
bool MagicUtilities_IsValidTelekinesisRef(Reference*);
bool Actor_GetCanDoFavor(Reference*, bool);
ReferenceHandle* TESObjectREFR_GetHandle(Reference*, ReferenceHandle*);
bool Workshop_QEnabled();
ReferenceHandle* Workshop_GetWorkshopPickRef(ReferenceHandle*);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ReferenceHandle*, Reference**);
bool TESObjectREFR_IsWorkshopNPC(Reference*);
bool TESObjectREFR_GetInterior(Reference*);
void* TES_GetWorldSpace(CellManager*);
void* TESWorldSpace_GetCellFromWorldCoord(void*, Point*);
bool TESObjectCELL_GetWaterHeight(void*, Point*, float*, ReferenceHandle*);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ReferenceHandle*, Reference**);
bool Actor_IsOnMount(Reference*);
bool TESObjectREFR_GetInteraction(Reference*, Instance**);
bool RefrInteraction_IsInteractionTarget_BSPointerHandle(Instance*, ReferenceHandle*);
PublishedResult* ViewCasterUpdateData_ctor(PublishedResult*, const PickResult*);
bool BSTValueEventSource_ViewCasterUpdateEvent_SetValueIfDifferent(PickData*, PublishedResult*);
struct Handle : ReferenceHandle {
    explicit Handle(Reference* ref) {
        if (ref && !(ref->handleRef.GetRefCount() & 1023))
            iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
        else
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(this, ref);
    }
};
static_assert(sizeof(hknpBody) == 0x90, "Body stride");
static_assert(sizeof(hknpCollisionResult) == 0x60, "Collision result stride");
static_assert(offsetof(Query, collector) == 0xd0, "Query collector");
static_assert(offsetof(Reference, activationRange) == 0xcd4, "Activation distance");
static_assert(offsetof(CameraState, zoom) == 0xec, "Camera zoom");
static_assert(sizeof(ViewCaster) == 0x78, "ViewCaster size");
static_assert(offsetof(ViewCaster, sphere) == 0x70, "ViewCaster shape offset");
static_assert(offsetof(ViewCaster, lock) == 0x60, "ViewCaster publication lock");
static_assert(offsetof(bhkWorld, world) == 0x60, "Physics world reference");
struct ReferencePointer {
    explicit ReferencePointer(Reference* apObject) : ptr(apObject) {}
    ~ReferencePointer() {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }
    operator Reference*() const { return ptr; }
    Reference* operator->() const { return ptr; }
    Reference* ptr;
};
// Q14: Keep the two lookup outputs local to their inline wrappers.
inline Reference* LookupWaterHandle(ReferenceHandle* handle) {
    Reference* ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, &ref);
    return ref;
}
inline Reference* LookupHandle(ReferenceHandle* handle) {
    Reference* ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, &ref);
    return ref;
}
// Q14: Extract W and estimate its reciprocal through output references. Refine once and mask zero at each use.
static __forceinline void RayLength(hkSimdFloat32& length, const hkVector4f& direction) {
    length.m_real = _mm_shuffle_ps(direction.m_quad, direction.m_quad, 255);
}
static __forceinline void EstimateReciprocal(hkSimdFloat32& estimate, const hkSimdFloat32& length) {
    estimate.m_real = _mm_rcp_ps(length.m_real);
}
static __forceinline float RelativeDistance(const hkSimdFloat32& value, const hkSimdFloat32& length,
                                            const hkSimdFloat32& estimate) {
    const __m128 zero = _mm_cmpeq_ps(length.m_real, _mm_setzero_ps());
    const __m128 two = *reinterpret_cast<const __m128*>(hkMath::hkSse_floatTwo);
    const __m128 error = _mm_sub_ps(two, _mm_mul_ps(length.m_real, estimate.m_real));
    const __m128 ratio = _mm_mul_ps(value.m_real, _mm_mul_ps(estimate.m_real, error));
    return _mm_cvtss_f32(_mm_andnot_ps(zero, ratio));
}
__forceinline float HitFraction(float fraction, const hkVector4f& direction) {
    hkSimdFloat32 value;
    value.setFromFloat(fraction);
    hkSimdFloat32 length;
    RayLength(length, direction);
    hkSimdFloat32 estimate;
    EstimateReciprocal(estimate, length);
    return RelativeDistance(value, length, estimate);
}

// src: matched 0x140e060a0 (bhkWorldLock)
class bhkWorldLock {
  public:
    enum LockType {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };
    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            pWorld = apWorld->world;
            if (pWorld) {
                if (eType == kRead)
                    hknpBSWorld_markForRead(pWorld);
                else
                    hknpBSWorld_markForWrite(pWorld);
            }
        } else {
            pWorld = 0;
            eType = kNone;
        }
    }
    ~bhkWorldLock() {
        if (pWorld) {
            if (eType == kRead)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }
    hknpBSWorld* pWorld;
    LockType eType;
};

struct WriteLockGuard {
    explicit WriteLockGuard(BSReadWriteLock& aLock) : lock(&aLock) { lock->LockForWrite(); }
    ~WriteLockGuard() {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

// src: matched 0x141d96830 (scoped thread-local memory context); our name
struct MemoryContext {
    explicit MemoryContext(int value) : previous(etMemContextS) { etMemContextS = value; }
    ~MemoryContext() { etMemContextS = previous; }

  private:
    int previous;
};

// Q14: Keep the grid lookup in a local and copy it only when set.
inline void* CellAt(CellManager* tes, Point* point) {
    void* cell = tes->interior;
    if (!cell) {
        void* found = TESWorldSpace_GetCellFromWorldCoord(TES_GetWorldSpace(tes), point);
        if (found)
            cell = found;
    }
    return cell;
}
// Q14: Return the hkSimdFloat32 estimate by reference, then refine and mask it in a separate inline step.
static __forceinline void EstimateInverseLength(hkSimdFloat32& estimate, const hkSimdFloat32& square) {
    estimate.m_real = _mm_rsqrt_ps(square.m_real);
}
static __forceinline __m128 RefineInverseLength(const hkSimdFloat32& square, const hkSimdFloat32& estimate) {
    const __m128 half = _mm_mul_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatHalf), estimate.m_real);
    const __m128 product = _mm_mul_ps(_mm_mul_ps(square.m_real, estimate.m_real), estimate.m_real);
    const __m128 inverse =
        _mm_mul_ps(half, _mm_sub_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatThree), product));
    return _mm_andnot_ps(_mm_cmple_ps(square.m_real, _mm_setzero_ps()), inverse);
}
// Q14: Scope the notification and write guard together in the inline publisher.
static __forceinline void Publish(ViewCaster* self, const PickResult& nextViewCasterData, const NiPoint3& hitPoint) {
    WriteLockGuard guard(self->lock);
    PublishedResult notification;
    BSTValueEventSource_ViewCasterUpdateEvent_SetValueIfDifferent(self, ViewCasterUpdateData_ctor(&notification, &nextViewCasterData));
    // Q14: Assign the optional value in each arm as in matched 0x14033b860.
    if (self->updated)
        self->collisionPoint = hitPoint;
    else {
        self->collisionPoint = hitPoint;
        self->updated = true;
    }
}
// Q14: Keep the dialogue handle and its second lookup in the inline dialogue check.
static __forceinline void CheckDialogue(PickResult& nextViewCasterData, const NiPointer<Reference>& spfarRef) {
    if (nextViewCasterData.locked == BSUntypedPointerHandle_21_5_hNull && spfarRef) {
        ReferenceHandle handle;
        ReferenceHandle* value = TESObjectREFR_GetHandle(spfarRef, &handle);
        if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->IsTarget(*value)) {
            ReferenceHandle copy;
            nextViewCasterData.locked = *TESObjectREFR_GetHandle(spfarRef, &copy);
        }
    }
}
// Q14: Keep the workshop lookup and its handle together in an inline helper.
static __forceinline Reference* WorkshopPick() {
    ReferenceHandle handle;
    ReferencePointer p(LookupHandle(Workshop_GetWorkshopPickRef(&handle)));
    return p && (TESObjectREFR_IsWorkshopNPC(p) || p->HasKeyword(WorkShopObject_DO_pForm)) ? p.ptr : 0;
}
// Q14: Scope the read lock to the inline shape cast.
static __forceinline void CastShape(bhkWorld* apWorld, ShapeCast& query, hknpAllHitsCollector& hitCollector) {
    bhkWorldLock worldLock(apWorld, bhkWorldLock::kRead);
    hknpWorld_castShape(apWorld->world, &query, &g_vectorfConstants_29_m128_f32_0, &hitCollector, 0);
}
// Q14: Construct triangle, query space, filter and shape info inside the inline ray cast.
static __forceinline void CastAgainstShape(hknpShape* shape, hknpBody* body, Ray& shapeRayQuery,
                                           hknpClosestHitCollector& collector) {
    QueryTriangle triangle;
    hknpInplaceTriangleShape_ctor(&triangle, 0);
    QuerySpace space(reinterpret_cast<HavokRef*>(&triangle));
    FilterData filterData;
    ShapeInfo info;
    info.shapeToWorld = &body->transform;
    hkSimdFloat32 rayLength;
    RayLength(rayLength, shapeRayQuery.ray.m_direction);
    collector.threshold = _mm_min_ps(collector.threshold, rayLength.m_real);
    shape->methods->CastRay(shape, &space, &shapeRayQuery, &filterData, &info, &collector);
}
// Q14: Convert the origin in a separate inline helper.
static __forceinline void ToHavokPosition(hkVector4f& hkfrom, const NiPoint3& arOrigin) {
    hkfrom(0) = fBS2HkScaleSC_ViewCaster * arOrigin.x;
    hkfrom(1) = fBS2HkScaleSC_ViewCaster * arOrigin.y;
    hkfrom(2) = fBS2HkScaleSC_ViewCaster * arOrigin.z;
    hkfrom(3) = 0.0f;
}

// src: PC_PDB_2019 0x1409de450
void ViewCaster::UpdatePickRef(bhkWorld* apWorld, const NiPoint3& arOrigin, const NiPoint3& arDirection,
                               unsigned int aCollisionGroup) {
    MemoryContext context(50);
    NiPoint3 hitPoint = {NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z};
    PickResult nextViewCasterData = {BSUntypedPointerHandle_21_5_hNull, BSUntypedPointerHandle_21_5_hNull, BSUntypedPointerHandle_21_5_hNull, BSUntypedPointerHandle_21_5_hNull, 0, 0, 0};
    if (this->sphere && apWorld) {
        hknpAllHitsCollector hitCollector;
        float cameraOffset = 0;
        float range;
        // Q14: Name the radii and range bounds before setting the sphere and choosing the larger range.
        void* cmd = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2);
        if (cmd) {
            range = fCommandRequestPickDistance_uValue_str;
            const float commandRadius = fBS2HkScaleSC_ViewCaster * fCommandActivatePickRadius_G_uValue_str;
            this->sphere->SetConvexRadius(commandRadius);
        } else {
            const float pickRadius = fActivatePickRadius_G_uValue_str * fBS2HkScaleSC_ViewCaster;
            this->sphere->SetConvexRadius(pickRadius);
            const float playerRange = pPlayer_2->activationRange;
            const float maxRange = fActivatePickLength_G_uValue_str;
            range = maxRange > playerRange ? maxRange : playerRange;
            if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->state && BSTSingletonSDMBase_pinstanceS_PlayerCamera->state->id >= 8) {
                // Q14: the state is read through a temporary smart pointer
                CameraState* state = CameraStatePtr(BSTSingletonSDMBase_pinstanceS_PlayerCamera->state).get();
                float heightAdjustment = 0;
                if (PlayerCamera_GetCameraNode(BSTSingletonSDMBase_pinstanceS_PlayerCamera)) {
                    NiPoint3 cameraPosition = PlayerCamera_GetCameraNode(BSTSingletonSDMBase_pinstanceS_PlayerCamera)->localTranslate;
                    cameraPosition.z -= pPlayer_2->cameraHeight;

                    heightAdjustment = cameraPosition.x - cameraPosition.y +
                                       cameraPosition.z * (cameraPosition.z > 0 ? f3rdPersonCameraBoneHeightMult_G_uValue_str : real_3f800000) +
                                       f3rdPersonCameraPickBoost_G_uValue_str;
                }
                Camera* camera = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
                // Q14: Compute zoom in both arms. Subtract the height adjustment in the first arm.
                if (!bApplyCameraNodeAnimations_G_uValue_str) {
                    float zoomDist = (fVanityModeMaxDist_G_uValue_str - fVanityModeMinDist_G_uValue_str) * state->zoom + fVanityModeMinDist_G_uValue_str;
                    zoomDist -= heightAdjustment;
                    cameraOffset = (zoomDist + heightAdjustment) * camera->collisionDistPercent;
                } else {
                    float zoomDist = (fVanityModeMaxDist_G_uValue_str - fVanityModeMinDist_G_uValue_str) * state->zoom + fVanityModeMinDist_G_uValue_str;
                    cameraOffset = (zoomDist + heightAdjustment) * camera->collisionDistPercent;
                }
                range += cameraOffset;
            }
        }
        // Q14: Write X, Y, W, Z in order and convert the distance before broadcasting it.
        hkVector4f hkdir;
        hkdir(0) = arDirection.x;
        hkdir(1) = arDirection.y;
        hkdir(3) = 0.0f;
        hkdir(2) = arDirection.z;
        hkVector4f hkfrom;
        ToHavokPosition(hkfrom, arOrigin);
        const float distanceInHavok = fBS2HkScaleSC_ViewCaster * range;
        hkSimdFloat32 castLength;
        castLength.m_real = _mm_set1_ps(distanceInHavok);
        hkVector4f hkto;
        hkto.setAddMul(hkfrom, hkdir, castLength);
        ShapeCast query(this->sphere, hkfrom, hkto);
        const CFilter castFilter(0, aCollisionGroup, 0);
        {
            hknpBSCustomCollisionFilter customFilter;
            customFilter.group = castFilter;
            customFilter.layerMask = 0x37c0eef7eULL;
            query.filterData.layer = hknpBSCustomCollisionFilter_QueryFilterValueSC;
            query.filter = &customFilter;
            CastShape(apWorld, query, hitCollector);
        }

        float nearestFraction = FLT_MAX, alternateDistance = FLT_MAX, axisDistance = FLT_MAX;
        Reference* nearest = 0;
        Reference* rejected = 0;
        Reference* secondary = 0;
        Node* hitNode = 0;
        Node* root = 0;
        bool tryAlternate = bUseFuzzyPicking_uValue_str, blocked = false, glass = false, behindGlass = false;
        // Q14: declaration order of these locals follows the order of the zero stores
        int previousLayer = 0, sightRays = 0, bodyRays = 0;
        if (hitCollector.hasHit()) {
            hitCollector.sortHits();
            NiPointer<Reference> current;
            hknpBodyId previousBody;
            previousBody.value = 0x7fffffff;
            for (int i = 0; i < hitCollector.getNumHits(); ++i) {
                const hknpCollisionResult& hit = hitCollector.getHits()[i];
                const CFilter filterInfo = hit.body.filter;
                // Q14: Cache the group and world pointer separately.
                const unsigned group = filterInfo.GetCollisionGroup();
                bool blockingGroup = group == 1 || group == 7;
                hknpBSWorld* worldNP = apWorld->world;
                hknpBody* body = &worldNP->GetBody(hit.body.id);
                Node* node = GetBodyNode(body);
                if (node) {
                    NiPointer<Reference> nodeRef(TESObjectREFR_FindReferenceFor3D(node));
                    if (nodeRef == pPlayer_2)
                        continue;
                    if (!BSTSingletonSDMBase_pinstanceS_VATS->current && nodeRef) {
                        if (nodeRef == rejected)
                            continue;
                        Reference* teammate = ActorCast(nodeRef);
                        if (teammate && !ViewCaster_IsCameraLookingAtTeammate(this, teammate)) {
                            rejected = nodeRef;
                            continue;
                        }
                    }
                    current = nodeRef;
                }
                Reference* actor = current ? ActorCast(current) : 0;
                ObjectInstance instance;
                float factivate = 0;
                BGSObjectInstance_ctor_TESForm(&instance, current, 0);
                BGSEntryPoint_HandleEntryPoint(0x4a, pPlayer_2, &instance, &factivate);
                if (!blockingGroup && (!current || factivate != 0.0f))
                    continue;

                if (filterInfo.GetCollisionLayer() == 8 || filterInfo.GetCollisionLayer() == 30) {
                    if (actor) {
                        const unsigned state = actor->state.GetLifeState();
                        if (state == 3 || state == 7)
                            continue;
                    }
                    if (filterInfo.GetCollisionLayer() == 8 && current && current->HasKeyword(InteractionUtils_GetPassengerMountKeyword()))
                        continue;
                }
                bool hidden = false;
                {
                    Node* parent = node;
                    Node* stop = current ? current->Get3D() : node;
                    for (; !hidden && parent && parent != stop; parent = parent->parent) {
                        hidden |= (parent->flags & 1) != 0;
                    }
                }
                if (hidden)
                    continue;
                const hknpBodyId bodyId = hit.body.id;
                if (bodyId.isValid() && bodyId != previousBody) {
                    previousBody = bodyId;
                    if (bodyRays < iMaxViewCasterPicksHavok_uValue_str) {
                        hkVector4f fromInShapeSpace, toInShapeSpace;
                        hkVector4f_setTransformedInversePos_hkTransformf(&fromInShapeSpace.m_quad, body, &hkfrom.m_quad);
                        hkVector4f_setTransformedInversePos_hkTransformf(&toInShapeSpace.m_quad, body, &hkto.m_quad);
                        // Q14: Count the ray after transforming both endpoints and cache the body layer after character lookup.
                        ++bodyRays;
                        Ray shapeRayQuery(fromInShapeSpace, toInShapeSpace);
                        shapeRayQuery.filterData.layer = castFilter.filter;
                        hknpClosestHitCollector collector;
                        hknpBSWorld* readLock = 0;
                        unsigned readMode = 2;
                        void* character = bhkNPCollisionObject_Getbhk_hknpBody(body);
                        const unsigned bodyLayer = body->filter & 127;
                        if (bodyLayer == 8 && character && bhkNPCollisionObject_IsTrigger(character) && !bhkAutoWorldMark_UseEmptyMarks) {
                            hknpBSWorld* world = apWorld->world;
                            if (world) {
                                hknpBSWorld_markForRead(world);
                                readLock = world;
                                readMode = 0;
                            }
                        }
                        hknpShape* m_shape = body->m_shape;
                        {
                            Monitor* stream = static_cast<Monitor*>(TlsGetValue(hkMonitorStream_m_instance));
                            stream->Mark("TtCastRay");
                            CastAgainstShape(m_shape, body, shapeRayQuery, collector);
                            stream->Mark(str_Et);
                        }
                        bool replace = (previousLayer == 11 || (previousLayer >= 26 && previousLayer <= 28)) &&
                                       filterInfo.GetCollisionLayer() != 1 && filterInfo.GetCollisionLayer() != 17;
                        if (collector.found) {
                            // Q14: Name the fraction and direction for both fraction calculations.
                            const float fraction = collector.hit.fraction;
                            const hkVector4f& direction = shapeRayQuery.ray.m_direction;
                            if (HitFraction(fraction, direction) < nearestFraction || replace) {
                                nearestFraction = HitFraction(fraction, direction);
                                nearest = current;
                                hitNode = node;
                                // Q14: Read the layer once here and test layers 26 through 28 with unsigned subtraction.
                                const unsigned layer = filterInfo.GetCollisionLayer();
                                previousLayer = layer;
                                if (!current && blockingGroup)
                                    blocked = true;
                                if (unsigned(layer - 26) > 2u) {
                                    if (glass)
                                        behindGlass = true;
                                } else
                                    glass = true;
                            }
                        }
                        if (readLock) {
                            if (!readMode)
                                hknpBSWorld_unmarkForRead(readLock);
                            else
                                hknpBSWorld_unmarkForWrite(readLock);
                        }
                    }
                }
                if (actor && bodyId.isValid())
                    nextViewCasterData.actor = Handle(actor);
                bool selectable = true;
                switch (filterInfo.GetCollisionLayer()) {
                    case 1:
                    case 13:
                    case 17:
                    case 18:
                    case 26:
                    case 27:
                    case 28:
                        selectable = false;
                        break;
                    case 30:
                        if (actor) {
                            ProcessInfo* process = Actor_GetCharController(actor);
                            if (process && process->state == 1) {
                                const unsigned state = actor->state.GetLifeState();
                                if (state == 3 || state == 7)
                                    selectable = false;
                            }
                        }
                        break;
                    case 6:
                        if (!bodyId.isValid())
                            selectable = false;
                        break;
                }
                // Q14: Nest selection so the loop ends with a single set of destructor calls.
                if (selectable && tryAlternate) {
                    hkVector4f offset;
                    offset.setSub(hit.position, hkfrom);
                    hkVector4f axis;
                    axis.setSub(hkto, hkfrom);
                    const hkSimdFloat32 square = axis.dot<3>(axis);
                    hkSimdFloat32 estimate;
                    EstimateInverseLength(estimate, square);
                    // Q14: Convert the refined scalar before multiplying the axis.
                    axis.mul(hkSimdFloat32::convert(RefineInverseLength(square, estimate)));
                    const hkSimdFloat32 along = axis.dot<3>(offset);
                    hkVector4f cross;
                    cross.setSubMul(offset, axis, along);
                    // Q14: Sum the squared components for reach and use a dot product for lateral distance.
                    hkVector4f squaredOffset;
                    squaredOffset.m_quad = _mm_mul_ps(offset.m_quad, offset.m_quad);
                    float reach = squaredOffset.horizontalAdd<3>().sqrt().getReal() * fHk2BSScaleSC_ViewCaster;
                    float lateral = cross.dot<3>(cross).sqrt().getReal() * fHk2BSScaleSC_ViewCaster;
                    if (lateral < axisDistance && sightRays < iMaxViewCasterPicksFuzzy_uValue_str) {
                        if (secondary && secondary == current) {
                            alternateDistance = reach;
                            axisDistance = lateral;
                        } else {
                            ++sightRays;
                            Query pd;
                            bhkPickData_ctor_hkVector4f(&pd, castFilter, hkfrom, hit.position);
                            hknpAllHitsCollector hresult;
                            pd.collector = &hresult;
                            pd.mode = 0;
                            pd.layers = 0x37c0eef7eULL;
                            bhkWorld_PickObject(apWorld, &pd);
                            if (!pd.bPickFailed) {
                                bool found = false;
                                for (int j = 0; !found && j < hresult.getNumHits(); ++j) {
                                    Node* hitScene = bhkPickData_GetNiAVObject_hknpRayCastQueryResult(&pd, &hresult.getHits()[j]);
                                    if (!hitScene)
                                        continue;
                                    NiPointer<Reference> spref(TESObjectREFR_FindReferenceFor3D(hitScene));
                                    const CFilter hitFilter = hitCollector.getHits()[i].body.filter;
                                    // Q14: Share one continue for the rejected reference and the unsigned layer range.
                                    if ((spref && spref == rejected) || hitFilter.GetCollisionLayer() - 26u <= 2u)
                                        continue;
                                    if (spref && spref == current) {
                                        j = hresult.getNumHits();
                                        secondary = current;
                                        alternateDistance = reach;
                                        axisDistance = lateral;
                                        hitNode = hitScene;
                                        root = node;
                                    }
                                    found = true;
                                }
                                if (!hresult.hasHit()) {
                                    secondary = current;
                                    alternateDistance = reach;
                                    hitNode = node;
                                    root = node;
                                    axisDistance = lateral;
                                }
                            }
                        }
                    }
                }
            }
            if (nearestFraction != FLT_MAX)
                nearestFraction *= range;
        }
        Reference* target = 0;
        float distance = FLT_MAX;
        bool rejectedTarget = false;
        if (nearest) {
            if (ViewCaster_IsActivatable(this, nearest)) {
                distance = nearestFraction;
                nextViewCasterData.hitNode = hitNode;
                nextViewCasterData.root = root;
                target = nearest;
            } else
                rejectedTarget = true;
        }
        if (tryAlternate && secondary &&
            ((!target && !rejectedTarget) || (target == secondary && alternateDistance < distance) ||
             IsPreferrablePickTarget(secondary, target))) {
            if (ViewCaster_IsActivatable(this, secondary)) {
                distance = alternateDistance;
                target = secondary;
                nextViewCasterData.hitNode = hitNode;
                nextViewCasterData.root = root;
            } else
                rejectedTarget = true;
        }
        if (!target && (blocked || rejectedTarget)) {
            distance = nearestFraction;
            nextViewCasterData.hitNode = hitNode;
            nextViewCasterData.root = root;
        }
        NiPointer<Reference> spfarRef;
        PlayerCharacter_GetAutoAimActor(pPlayer_2, &spfarRef);
        if (spfarRef && (!ViewCaster_IsActivatable(this, spfarRef) || spfarRef == rejected || !ViewCaster_IsCameraLookingAtTeammate(this, spfarRef))) {
            spfarRef = 0;
        }
        if (!target && !blocked && !rejectedTarget) {
            if (PlayerCharacter_CanActivateAtADistance(pPlayer_2, spfarRef))
                target = spfarRef;
        } else {
            Reference* actor = target ? ActorCast(target) : 0;
            const ReferenceHandle targetHandle = Handle(target);
            if (behindGlass && (!actor || actor->IsDead(true) || (pPlayer_2->state.weaponFlags & 0x3800) == 0x800))
                target = 0;
            else if (!actor && distance - cameraOffset <= pPlayer_2->activationRange && MagicUtilities_IsValidTelekinesisRef(target))
                nextViewCasterData.grab = targetHandle;
            else if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->IsTarget(targetHandle))
                nextViewCasterData.locked = targetHandle;
            float maxReach = (PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2) || (actor && Actor_GetCanDoFavor(actor, false))) ? fCommandRequestPickDistance_uValue_str
                                                                                                      : fActivatePickLength_G_uValue_str;
            if (distance - cameraOffset > maxReach &&
                !(actor && actor->race && actor->race->unk1ac == 3 && distance - cameraOffset <= fLargeActivatePickLength_G_uValue_str))
                target = 0;
        }
        CheckDialogue(nextViewCasterData, spfarRef);
        if (Workshop_QEnabled()) {
            target = WorkshopPick();
        }
        nextViewCasterData.target = Handle(target);
        if (target) {
            unsigned type = target->base->formType;
            switch (type) {
                case 31:
                case 32:
                case 40:
                case 41:
                case 42:
                case 55:
                    break;
                default:
                    nextViewCasterData.actor = nextViewCasterData.target;
                    break;
            }
        } else if (blocked || rejectedTarget)
            nextViewCasterData.actor = nextViewCasterData.target;
        hitPoint = arOrigin + arDirection * distance;
        if (!target && !TESObjectREFR_GetInterior(pPlayer_2) && !PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2) &&
            !pPlayer_2->HasUnk43cTopBit()) {
            NiPoint3 pickpoint;
            if (distance != FLT_MAX)
                pickpoint = hitPoint;
            else
                pickpoint = arOrigin + arDirection * range;
            void* cell = CellAt(tes_2, &pickpoint);
            if (cell) {
                ReferenceHandle hwaterref = BSUntypedPointerHandle_21_5_hNull;
                float fwaterheight = -FLT_MAX;
                if (TESObjectCELL_GetWaterHeight(cell, &pickpoint, &fwaterheight, &hwaterref) && fwaterheight > pickpoint.z) {
                    ReferencePointer spwaterRef(LookupWaterHandle(&hwaterref));
                    if (ViewCaster_IsActivatable(this, spwaterRef))
                        nextViewCasterData.target = hwaterref;
                }
            }
        }
    }
    if (Actor_IsOnMount(pPlayer_2)) {
        Instance* spinteraction = 0;
        if (TESObjectREFR_GetInteraction(pPlayer_2, &spinteraction) && RefrInteraction_IsInteractionTarget_BSPointerHandle(spinteraction, &nextViewCasterData.actor))
            nextViewCasterData.actor = BSUntypedPointerHandle_21_5_hNull;
        Instance* p = spinteraction;
        if (p && !p->DecRef())
            delete p;
    }
    Publish(this, nextViewCasterData, hitPoint);
}
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
