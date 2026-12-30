#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Explosion
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "hknpCollisionTypes.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "OBJ_REFR.h"
#include "Setting.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hknpQueryFilterData.h"

// Q14: the kit's NiPoint3A declares no alignment: a private subclass, aligned to 16 bytes, for the points used as SIMD values
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) : NiPoint3A(pt) {}
    AlignedPoint3A(const NiPoint3A& pt) { _mm_store_ps(&x, pt); }
    AlignedPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }
    const AlignedPoint3A& operator=(const __m128& kV) { _mm_store_ps(&x, kV); return *this; }
    const AlignedPoint3A& operator=(const NiPoint3A& pt) { _mm_store_ps(&x, pt); return *this; }
    operator __m128() const { return _mm_load_ps(&x); }
    AlignedPoint3A operator-(const NiPoint3A& pt) const { return AlignedPoint3A(_mm_sub_ps(*this, pt)); }
    AlignedPoint3A& operator-=(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_sub_ps(*this, pt)); return *this; }
};

class TESObjectCELL;
class BGSTextureSet;
class BGSMaterialType;
class NiCamera;
class Projectile;
class bhkPickData;

// src: PC_PDB_2019 (NiAVObject: the world bound's radius at its offset)
class NiAVObject : public NiRefObject
{
public:
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070,
        unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8;
    NiPoint3 kWorldBoundCenter;   // 0xb0
    float fWorldBoundRadius;      // 0xbc
};

// src: PC_PDB_2019 (LOADED_REF_DATA: the flags at their offset)
struct LOADED_REF_DATA
{
    uint64_t unk000, unk008, unk010, unk018;
    unsigned short usFlags;   // 0x20

    // Q14: one bit of the loaded data's flags
    bool GetFlag(unsigned int auiBit) const { return ((usFlags >> auiBit) & 1) != 0; }
};

// src: PDB 1.10.155 (the reference: bases, the virtual slots up to the projectile test, members at their offsets)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnnamedSlot74();   // slot 74 (+0x250)
    virtual void UnnamedSlot75();   // slot 75 (+0x258)
    virtual void UnnamedSlot76();   // slot 76 (+0x260)
    virtual void UnnamedSlot77();   // slot 77 (+0x268)
    virtual void UnnamedSlot78();   // slot 78 (+0x270)
    virtual void UnnamedSlot79();   // slot 79 (+0x278)
    virtual void UnnamedSlot80();   // slot 80 (+0x280)
    virtual void UnnamedSlot81();   // slot 81 (+0x288)
    virtual void UnnamedSlot82();   // slot 82 (+0x290)
    virtual void UnnamedSlot83();   // slot 83 (+0x298)
    virtual void UnnamedSlot84();   // slot 84 (+0x2a0)
    virtual void UnnamedSlot85();   // slot 85 (+0x2a8)
    virtual void UnnamedSlot86();   // slot 86 (+0x2b0)
    virtual void UnnamedSlot87();   // slot 87 (+0x2b8)
    virtual void UnnamedSlot88();   // slot 88 (+0x2c0)
    virtual void UnnamedSlot89();   // slot 89 (+0x2c8)
    virtual void UnnamedSlot90();   // slot 90 (+0x2d0)
    virtual void UnnamedSlot91();   // slot 91 (+0x2d8)
    virtual void UnnamedSlot92();   // slot 92 (+0x2e0)
    virtual void UnnamedSlot93();   // slot 93 (+0x2e8)
    virtual void UnnamedSlot94();   // slot 94 (+0x2f0)
    virtual void UnnamedSlot95();   // slot 95 (+0x2f8)
    virtual void UnnamedSlot96();   // slot 96 (+0x300)
    virtual void UnnamedSlot97();   // slot 97 (+0x308)
    virtual void UnnamedSlot98();   // slot 98 (+0x310)
    virtual void UnnamedSlot99();   // slot 99 (+0x318)
    virtual void UnnamedSlot100();   // slot 100 (+0x320)
    virtual void UnnamedSlot101();   // slot 101 (+0x328)
    virtual void UnnamedSlot102();   // slot 102 (+0x330)
    virtual void UnnamedSlot103();   // slot 103 (+0x338)
    virtual void UnnamedSlot104();   // slot 104 (+0x340)
    virtual void UnnamedSlot105();   // slot 105 (+0x348)
    virtual void UnnamedSlot106();   // slot 106 (+0x350)
    virtual void UnnamedSlot107();   // slot 107 (+0x358)
    virtual void UnnamedSlot108();   // slot 108 (+0x360)
    virtual void UnnamedSlot109();   // slot 109 (+0x368)
    virtual void UnnamedSlot110();   // slot 110 (+0x370)
    virtual void UnnamedSlot111();   // slot 111 (+0x378)
    virtual void UnnamedSlot112();   // slot 112 (+0x380)
    virtual void UnnamedSlot113();   // slot 113 (+0x388)
    virtual void UnnamedSlot114();   // slot 114 (+0x390)
    virtual void UnnamedSlot115();   // slot 115 (+0x398)
    virtual void UnnamedSlot116();   // slot 116 (+0x3a0)
    virtual void UnnamedSlot117();   // slot 117 (+0x3a8)
    virtual void UnnamedSlot118();   // slot 118 (+0x3b0)
    virtual void UnnamedSlot119();   // slot 119 (+0x3b8)
    virtual void UnnamedSlot120();   // slot 120 (+0x3c0)
    virtual void UnnamedSlot121();   // slot 121 (+0x3c8)
    virtual void UnnamedSlot122();   // slot 122 (+0x3d0)
    virtual void UnnamedSlot123();   // slot 123 (+0x3d8)
    virtual void UnnamedSlot124();   // slot 124 (+0x3e0)
    virtual void UnnamedSlot125();   // slot 125 (+0x3e8)
    virtual void UnnamedSlot126();   // slot 126 (+0x3f0)
    virtual void UnnamedSlot127();   // slot 127 (+0x3f8)
    virtual void UnnamedSlot128();   // slot 128 (+0x400)
    virtual void UnnamedSlot129();   // slot 129 (+0x408)
    virtual void UnnamedSlot130();   // slot 130 (+0x410)
    virtual void UnnamedSlot131();   // slot 131 (+0x418)
    virtual void UnnamedSlot132();   // slot 132 (+0x420)
    virtual void UnnamedSlot133();   // slot 133 (+0x428)
    virtual void UnnamedSlot134();   // slot 134 (+0x430)
    virtual void UnnamedSlot135();   // slot 135 (+0x438)
    virtual void UnnamedSlot136();   // slot 136 (+0x440)
    virtual void UnnamedSlot137();   // slot 137 (+0x448)
    virtual void UnnamedSlot138();   // slot 138 (+0x450)
    virtual void UnnamedSlot139();   // slot 139 (+0x458)
    virtual void UnnamedSlot140();   // slot 140 (+0x460)
    virtual void UnnamedSlot141();   // slot 141 (+0x468)
    virtual void UnnamedSlot142();   // slot 142 (+0x470)
    virtual void UnnamedSlot143();   // slot 143 (+0x478)
    virtual void UnnamedSlot144();   // slot 144 (+0x480)
    virtual void UnnamedSlot145();   // slot 145 (+0x488)
    virtual void UnnamedSlot146();   // slot 146 (+0x490)
    virtual void UnnamedSlot147();   // slot 147 (+0x498)
    virtual void UnnamedSlot148();   // slot 148 (+0x4a0)
    virtual void UnnamedSlot149();   // slot 149 (+0x4a8)
    virtual void UnnamedSlot150();   // slot 150 (+0x4b0)
    virtual void UnnamedSlot151();   // slot 151 (+0x4b8)
    virtual void UnnamedSlot152();   // slot 152 (+0x4c0)
    virtual void UnnamedSlot153();   // slot 153 (+0x4c8)
    virtual void UnnamedSlot154();   // slot 154 (+0x4d0)
    virtual void UnnamedSlot155();   // slot 155 (+0x4d8)
    virtual void UnnamedSlot156();   // slot 156 (+0x4e0)
    virtual void UnnamedSlot157();   // slot 157 (+0x4e8)
    virtual void UnnamedSlot158();   // slot 158 (+0x4f0)
    virtual void UnnamedSlot159();   // slot 159 (+0x4f8)
    virtual void UnnamedSlot160();   // slot 160 (+0x500)
    virtual void UnnamedSlot161();   // slot 161 (+0x508)
    virtual void UnnamedSlot162();   // slot 162 (+0x510)
    virtual void UnnamedSlot163();   // slot 163 (+0x518)
    virtual void UnnamedSlot164();   // slot 164 (+0x520)
    virtual void UnnamedSlot165();   // slot 165 (+0x528)
    virtual void UnnamedSlot166();   // slot 166 (+0x530)
    virtual void UnnamedSlot167();   // slot 167 (+0x538)
    virtual void UnnamedSlot168();   // slot 168 (+0x540)
    virtual void UnnamedSlot169();   // slot 169 (+0x548)
    virtual void UnnamedSlot170();   // slot 170 (+0x550)
    virtual void UnnamedSlot171();   // slot 171 (+0x558)
    virtual void UnnamedSlot172();   // slot 172 (+0x560)
    virtual void UnnamedSlot173();   // slot 173 (+0x568)
    virtual void UnnamedSlot174();   // slot 174 (+0x570)
    virtual void UnnamedSlot175();   // slot 175 (+0x578)
    virtual void UnnamedSlot176();   // slot 176 (+0x580)
    virtual void UnnamedSlot177();   // slot 177 (+0x588)
    virtual void UnnamedSlot178();   // slot 178 (+0x590)
    virtual void UnnamedSlot179();   // slot 179 (+0x598)
    virtual void* UnnamedSlot180();   // slot 180 (+0x5a0)
    virtual void UnnamedSlot181();   // slot 181 (+0x5a8)
    virtual Projectile* GetAsProjectile();   // slot 182 (+0x5b0)
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    // Q14: one of the loaded data's flags, false without loaded data
    bool GetLoadedFlag(unsigned int auiBit) const { return pLoadedData ? pLoadedData->GetFlag(auiBit) : false; }

    uint64_t unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090,
        unk098, unk0a0, unk0a8, unk0b0;
    TESObjectCELL* pParentCell;    // 0xb8
    OBJ_REFR data;                 // 0xc0
    LOADED_REF_DATA* pLoadedData;  // 0xf0
    uint64_t unk0f8, unk100, unk108;
};

float TESObjectREFR_GetModelBoundSize(TESObjectREFR* apRef);   // TESObjectREFR::GetModelBoundXYSize
void* TESObjectREFR_IsHazard(TESObjectREFR* apRef);   // TESObjectREFR::IsHazard
NiCamera* Main_WorldRootCamera();                   // Main::MenuRootCamera

// Q14: the reference as an actor when its form type says so
inline TESObjectREFR* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? apRef : 0;
}

// Q14: the collision filter word: the layer and flags in the low half, the group in the high half
class CFilter
{
public:
    CFilter(unsigned int aFilter) : uiFilter(aFilter) {}
    unsigned short GetGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    unsigned int uiFilter;
};


// src: PC_PDB_2019 (bhkNPCollisionObject: the scene object at its offset)
class bhkNPCollisionObject
{
public:
    bool IsBodyStatic() const;

    uint64_t unk000, unk008;
    NiAVObject* pSceneObject;   // 0x10
};


// src: Havok 2014.1.0 SDK, hknpWorld (the bodies and the thread check at their offsets)
class hknpBSWorld : public hkReferencedObject
{
public:
    // Q14: the scoped read access on the world: acquired by the constructor, released by the destructor
    class ReadAccess
    {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& arCheck) : m_check(arCheck) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    // Q14: hknpWorld::getBody with the read access check around it, forced inline as hknpWorld.h declares it (HK_FORCE_INLINE)
    __forceinline const hknpBody& getBody(hknpBodyId aId)
    {
        ReadAccess kAccess(m_threadSafetyCheck);
        return m_bodies[aId.value()];
    }

    hkUint64 unknown010;
    hkUint64 unknown018;
    hkArray<hknpBody> m_bodies;       // 0x20
    hkUint64 unknown030;
    hkUint64 unknown038;
    hkUint64 unknown040;
    hkUint64 unknown048;
    hkUint64 unknown050;
    hkUint64 unknown058;
    hkUint64 unknown060;
    hkUint64 unknown068;
    hkUint64 unknown070;
    hkUint64 unknown078;
    hkUint64 unknown080;
    hkUint64 unknown088;
    hkUint64 unknown090;
    hkUint64 unknown098;
    hkUint64 unknown0a0;
    hkUint64 unknown0a8;
    hkUint64 unknown0b0;
    hkUint64 unknown0b8;
    hkUint64 unknown0c0;
    hkUint64 unknown0c8;
    hkUint64 unknown0d0;
    hkUint64 unknown0d8;
    hkUint64 unknown0e0;
    hkUint64 unknown0e8;
    hkUint64 unknown0f0;
    hkUint64 unknown0f8;
    hkUint64 unknown100;
    hkUint64 unknown108;
    hkUint64 unknown110;
    hkUint64 unknown118;
    hkUint64 unknown120;
    hkUint64 unknown128;
    hkUint64 unknown130;
    hkUint64 unknown138;
    hkUint64 unknown140;
    hkUint64 unknown148;
    hkUint64 unknown150;
    hkUint64 unknown158;
    hkUint64 unknown160;
    hkUint64 unknown168;
    hkUint64 unknown170;
    hkUint64 unknown178;
    hkUint64 unknown180;
    hkUint64 unknown188;
    hkUint64 unknown190;
    hkUint64 unknown198;
    hkUint64 unknown1a0;
    hkUint64 unknown1a8;
    hkUint64 unknown1b0;
    hkUint64 unknown1b8;
    hkUint64 unknown1c0;
    hkUint64 unknown1c8;
    hkUint64 unknown1d0;
    hkUint64 unknown1d8;
    hkUint64 unknown1e0;
    hkUint64 unknown1e8;
    hkUint64 unknown1f0;
    hkUint64 unknown1f8;
    hkUint64 unknown200;
    hkUint64 unknown208;
    hkUint64 unknown210;
    hkUint64 unknown218;
    hkUint64 unknown220;
    hkUint64 unknown228;
    hkUint64 unknown230;
    hkUint64 unknown238;
    hkUint64 unknown240;
    hkUint64 unknown248;
    hkUint64 unknown250;
    hkUint64 unknown258;
    hkUint64 unknown260;
    hkUint64 unknown268;
    hkUint64 unknown270;
    hkUint64 unknown278;
    hkUint64 unknown280;
    hkUint64 unknown288;
    hkUint64 unknown290;
    hkUint64 unknown298;
    hkUint64 unknown2a0;
    hkUint64 unknown2a8;
    hkUint64 unknown2b0;
    hkUint64 unknown2b8;
    hkUint64 unknown2c0;
    hkUint64 unknown2c8;
    hkUint64 unknown2d0;
    hkUint64 unknown2d8;
    hkUint64 unknown2e0;
    hkUint64 unknown2e8;
    hkUint64 unknown2f0;
    hkUint64 unknown2f8;
    hkUint64 unknown300;
    hkUint64 unknown308;
    hkUint64 unknown310;
    hkUint64 unknown318;
    hkUint64 unknown320;
    hkUint64 unknown328;
    hkUint64 unknown330;
    hkUint64 unknown338;
    hkUint64 unknown340;
    hkUint64 unknown348;
    hkUint64 unknown350;
    hkUint64 unknown358;
    hkUint64 unknown360;
    hkUint64 unknown368;
    hkUint64 unknown370;
    hkUint64 unknown378;
    hkUint64 unknown380;
    hkUint64 unknown388;
    hkUint64 unknown390;
    hkUint64 unknown398;
    hkUint64 unknown3a0;
    hkUint64 unknown3a8;
    hkUint64 unknown3b0;
    hkUint64 unknown3b8;
    hkUint64 unknown3c0;
    hkUint64 unknown3c8;
    hkUint64 unknown3d0;
    hkUint64 unknown3d8;
    hkUint64 unknown3e0;
    hkUint64 unknown3e8;
    hkUint64 unknown3f0;
    hkUint64 unknown3f8;
    hkUint64 unknown400;
    hkUint64 unknown408;
    hkUint64 unknown410;
    hkUint64 unknown418;
    hkUint64 unknown420;
    hkUint64 unknown428;
    hkUint64 unknown430;
    hkUint64 unknown438;
    hkUint64 unknown440;
    hkUint64 unknown448;
    hkUint64 unknown450;
    hkUint64 unknown458;
    hkUint64 unknown460;
    hkUint64 unknown468;
    hkUint64 unknown470;
    hkUint64 unknown478;
    hkUint64 unknown480;
    hkUint64 unknown488;
    hkUint64 unknown490;
    hkUint64 unknown498;
    hkUint64 unknown4a0;
    hkUint64 unknown4a8;
    hkUint64 unknown4b0;
    hkUint64 unknown4b8;
    hkUint64 unknown4c0;
    hkUint64 unknown4c8;
    hkUint64 unknown4d0;
    hkUint64 unknown4d8;
    hkUint64 unknown4e0;
    hkUint64 unknown4e8;
    hkUint64 unknown4f0;
    hkUint64 unknown4f8;
    hkUint64 unknown500;
    hkUint64 unknown508;
    hkUint64 unknown510;
    hkUint64 unknown518;
    hkUint64 unknown520;
    hkUint64 unknown528;
    hkUint64 unknown530;
    hkUint64 unknown538;
    hkUint64 unknown540;
    hkUint64 unknown548;
    hkUint64 unknown550;
    hkUint64 unknown558;
    hkUint64 unknown560;
    hkUint64 unknown568;
    hkUint64 unknown570;
    hkUint64 unknown578;
    hkUint64 unknown580;
    hkUint64 unknown588;
    hkUint64 unknown590;
    hkUint64 unknown598;
    hkUint64 unknown5a0;
    hkUint64 unknown5a8;
    hkUint64 unknown5b0;
    hkUint64 unknown5b8;
    hkUint64 unknown5c0;
    hkUint64 unknown5c8;
    hkUint64 unknown5d0;
    hkUint64 unknown5d8;
    hkUint64 unknown5e0;
    hkUint64 unknown5e8;
    hkUint64 unknown5f0;
    hkUint64 unknown5f8;
    hkUint64 unknown600;
    hkUint64 unknown608;
    hkUint64 unknown610;
    hkUint64 unknown618;
    hkUint64 unknown620;
    hkUint64 unknown628;
    hkUint64 unknown630;
    hkUint64 unknown638;
    hkUint64 unknown640;
    hkUint64 unknown648;
    hkUint64 unknown650;
    hkUint64 unknown658;
    hkUint64 unknown660;
    hkUint64 unknown668;
    hkUint64 unknown670;
    hkUint64 unknown678;
    hkUint64 unknown680;
    hkUint64 unknown688;
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// src: PC_PDB_2019 (bhkWorld: the Havok world at its offset)
class bhkWorld
{
public:
    bool PickObject(bhkPickData& arPickData);

    hkUint64 unknown000;
    hkUint64 unknown008;
    hkUint64 unknown010;
    hkUint64 unknown018;
    hkUint64 unknown020;
    hkUint64 unknown028;
    hkUint64 unknown030;
    hkUint64 unknown038;
    hkUint64 unknown040;
    hkUint64 unknown048;
    hkUint64 unknown050;
    hkUint64 unknown058;
    hknpBSWorld* pWorld;   // 0x60
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
    void AddDecal(class DECAL_CREATION_DATA& arDecalData, bool abForceAdd);
};

class TES
{
public:
    TESObjectCELL* GetCellForPoint(NiPoint3 kPoint);
};

extern TES* tes;

// src: Havok 2014.1.0 SDK, hknpCollisionResult
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_hitResult = 0;
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId(0x7fffffff);
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId(0x7fffffff);
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

// src: Havok 2014.1.0 SDK, hknpCollisionQueryCollector.h
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: Havok 2014.1.0 SDK, hknpAllHitsCollector.h
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    // Q14: forced inline, as hknpAllHitsCollector.h declares the constructor and destructor (HK_FORCE_INLINE)
    __forceinline hknpAllHitsCollector() { reset(); }
    virtual __forceinline ~hknpAllHitsCollector() { reset(); }

    virtual void reset()
    {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const { return m_hits.getSize() > 0; }
    virtual int getNumHits() const { return m_hits.getSize(); }
    virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }

    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

// src: PC_PDB_2019 (the explosion's collector: the virtual hit list)
class hknpClosestUniqueBodyIdHitCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpClosestUniqueBodyIdHitCollector();
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
};

// src: PC_PDB_2019 (hknpUniqueBodyIdHitCollector: the out-of-line constructor and destructor, the hits at their offset)
class hknpUniqueBodyIdHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpUniqueBodyIdHitCollector();
    virtual ~hknpUniqueBodyIdHitCollector();
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkInplaceArray<hknpCollisionResult, 10> m_hits;   // 0x20
    hkRefPtr<const hknpBSWorld> m_spWorld;            // 0x3f0
};


class hknpCollisionFilter;
struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;                      // 00
    hknpQueryFilterData m_filterData;    // 08
    hkUint8 m_levelOfDetail;             // 18
};

// src: PDB 1.10.155 (struct hknpRayCastQuery: the ray and the flags at their offsets, the size, 0x60)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;                       // 20
    hkUint32 m_flags;                    // 50
};

// src: PDB 1.10.155 (class bhkPickData: members at their offsets, the size, 0xe0)
class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        COLLECTOR_ALL_HITS = 0,
        COLLECTOR_CLOSEST = 3
    };

    bhkPickData(CFilter aFilter, const NiPoint3& arStart, const NiPoint3& arDirection, float afLength);
    NiAVObject* GetNiAVObject(const hknpRayCastQueryResult& arResult) const;

    hknpRayCastQuery npCastQuery;                  // 00
    hknpCollisionResult npResult;                  // 60
    hkRefPtr<const hknpBSWorld> spCastWorld;       // c0
    unsigned __int64 CustomCollideLayers;          // c8
    hknpCollisionQueryCollector* pnpCollector;     // d0
    COLLECTOR_TYPE eCollectorType;                 // d8
    bool IncrementPickTime;                        // dc
    bool AllowFailedPicks;                         // dd
    bool bPickFailed;                              // de
};

namespace bhkUtilFunctions
{
    NiAVObject* GetAVObjectFromBodyID(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
    unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int auiShapeKey);
    bool IsRaycastResultBackfaceHit(const hknpRayCastQueryResult& arResult, const bhkWorld& arWorld);
}

namespace BSRandom
{
    float Float(float fMin, float fMax);
    float FloatTwoPi();
    int Int(int iMin, int iMax);
}

namespace DecalCaster
{
    enum CUSTOM_PICK
    {
        CUSTOM_PICK_DEFAULT = 0
    };
    unsigned __int64 GenerateDecalLayerCollisions(CUSTOM_PICK ePick, bool bGenerate);
    void GetPenetrations(bhkWorld* apWorld, const NiPoint3A& arPoint, float afRadius, hknpCollisionQueryCollector& arCollector, unsigned __int64 auiLayers);
}

class BSUtilities
{
public:
    static void GetRotationZToVectorTranspose(const NiPoint3A& av3Dir, NiMatrix3& arMat);
};

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();
};

bool PointInFrustum(NiPoint3 kPoint, NiCamera* apCamera, float afRadius);

// the engine's colour: red, green and blue
class NiColor
{
public:
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}

    float r;
    float g;
    float b;
};

// src: PC_PDB_2019 (DECAL_CREATION_DATA: members at their offsets, the out-of-line constructor)
class DECAL_CREATION_DATA
{
public:
    DECAL_CREATION_DATA();

    NiMatrix3 kProjection;                  // 0x00
    NiPoint3A pOrigin;                      // 0x30
    NiPoint3A pDirection;                   // 0x40
    NiPoint3A pSurfaceNormal;               // 0x50
    unsigned int hObjRefr;                  // 0x60
    NiPointer<NiAVObject> spAVObj;          // 0x68
    NiAVObject* pClone;                     // 0x70
    BGSTextureSet* pTexSet;                 // 0x78
    BGSTextureSet* pTexSet2;                // 0x80
    int iIndex;                             // 0x88
    float fDecalWidth;                      // 0x8c
    float fDecalHeight;                     // 0x90
    float fDecalDepth;                      // 0x94
    TESObjectCELL* pParentCell;             // 0x98
    float fParallaxOcclusionScale;          // 0xa0
    NiAVObject* pSkinnedDecalNode;          // 0xa8
    float fSpecular;                        // 0xb0
    float fDecalEpsilon;                    // 0xb4
    float fPlacementRadius;                 // 0xb8
    NiColor kVertexColor;                   // 0xbc
    int iBodyParts;                         // 0xc8
    unsigned char cSubTex;                  // 0xcc
    bool bPermanent;                        // 0xcd
    bool bParallaxOcclusionShadows;         // 0xce
    bool bAlphaTesting;                     // 0xcf
    bool bAlphaBlending;                    // 0xd0
    bool bMultiplicativeBlending;           // 0xd1
    unsigned char ucParallaxOcclusionMaxPasses;   // 0xd2
    bool bModelSpace;                       // 0xd3
    bool bForceFade;                        // 0xd4
    bool bTwoSided;                         // 0xd5
    bool bPreprocessed;                     // 0xd6
    bool bManualSaveLoad;                   // 0xd7
    unsigned int uiSceneGraphIndex;         // 0xd8
    float fDecalLifetime;                   // 0xdc
    bool bDynamic;                          // 0xe0
};

class BGSDecalManager
{
public:
    static bool IsValidDecalImpact(TESObjectREFR* apReference);
};

// src: PC_PDB_2019 (DecalData: the sizes, the parallax values, the flags and the colour)
struct DecalData
{
    float fDecalMinWidth;                 // 0x00
    float fDecalMaxWidth;                 // 0x04
    float fDecalMinHeight;                // 0x08
    float fDecalMaxHeight;                // 0x0c
    float fDepth;                         // 0x10
    float fShininess;                     // 0x14
    float fParallaxScale;                 // 0x18
    unsigned char cParallaxPasses;        // 0x1c
    unsigned char cFlags;                 // 0x1d
    unsigned char unknown01E;
    unsigned char unknown01F;
    unsigned char ucColorR;               // 0x20
    unsigned char ucColorG;               // 0x21
    unsigned char ucColorB;               // 0x22
};

// src: PC_PDB_2019 (TESModel: the model name accessor)
class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel();   // slot 7 (+0x38)

    uint64_t unk008, unk010, unk018, unk020, unk028;
};

// src: PC_PDB_2019 (BGSImpactData: the model, Data, the texture sets and DData at their offsets)
class BGSImpactData : public TESForm
{
public:
    enum ORIENTATION
    {
        ORIENT_SURFACE_NORMAL = 0
    };

    static void CalculateOrientationVector(ORIENTATION aeOrient, const NiPoint3A& arMovement, const NiPoint3A& arNormal, bool abFlip, NiPoint3A& arResult);

    TESModel Model;                       // 0x20
    float fEffectDuration;                // 0x50
    ORIENTATION eOrient;                  // 0x54
    float fAngleThreshold;                // 0x58
    float fPlacementRadius;               // 0x5c
    hkUint64 unknown060;
    BGSTextureSet* pDecalTextureSet;      // 0x68
    BGSTextureSet* pDecalTextureSet2;     // 0x70
    hkUint64 unknown078, unknown080, unknown088, unknown090;
    DecalData DData;                      // 0x98
};

class BGSImpactDataSet
{
public:
    BGSImpactData* GetImpactData(const BGSMaterialType* apMaterial);
};

class BGSMaterialType
{
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int auiID);
};

// src: PC_PDB_2019 (BGSExplosion: the impact data set at its offset)
class BGSExplosion : public TESForm
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080,
        unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8;
    BGSImpactDataSet* pImpactDataSet;   // 0xf0
};

class BSTempEffectParticle
{
public:
    static BSTempEffectParticle* Spawn(TESObjectCELL* apCell, float afLifetime, const char* apModelName, const NiPoint3& arRotation, const NiPoint3& arPosition, float afScale, unsigned int auiFlags, NiAVObject* apTarget);
};

class BGSImpactManager
{
public:
    // src: PC_PDB_2019 (ImpactSoundData: members at their offsets)
    struct ImpactSoundData
    {
        BGSImpactData* pImpactData;     // 0x00
        const NiPoint3A* pLocation;     // 0x08
        NiAVObject* pObject;            // 0x10
        void* pSound1;                  // 0x18
        void* pSound2;                  // 0x20
        bool bPlaySound1;               // 0x28
        bool bPlaySound2;               // 0x29
        bool bSwapSounds;               // 0x2a
        void* pUnk30;                   // 0x30
    };
    struct ImpactSoundDebugData
    {
    };

    bool PlayImpactDataSounds(ImpactSoundData& arData, const ImpactSoundDebugData& arDebugData);
};

extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
extern SettingT<GameSettingCollection> fExplosionDecalMinObjectSize;
extern SettingT<INISettingCollection> fDebrisDecalTimer;
extern float BSPrecisionTimer_fFrequencyMS;
extern int Main_iSceneIsComplex;
extern __m128 vHk2BSScaleSC_Explosion;   // vHk2BSScaleSC
extern const __m128 DirectX_g_XMInfinity;   // the infinity of every lane

// Q14: the decal pass's time budget: the start time and the allowed ticks
struct DecalTimeBudget
{
    __int64 iStart;   // 0x0
    __int64 iLimit;   // 0x8
};
extern DecalTimeBudget Explosion_DebrisTimer;
// Q14: ApplyImpactDecals' local static customDecalCollision and its first-use flag, written out as file statics
static unsigned __int64 customDecalCollision_Explosion;   // customDecalCollision: the layers the decal rays collide with, made on first use
static unsigned int S19_Explosion;       // bit 0 is set once the layers are made

// Q14: starts the time budget for the given milliseconds
inline void StartTimeBudget(float afMilliseconds)
{
    Explosion_DebrisTimer.iStart = BSPrecisionTimer::GetTimer();
    Explosion_DebrisTimer.iLimit = (__int64)(afMilliseconds * BSPrecisionTimer_fFrequencyMS);
}

// Q14: whether the time budget is used up
inline bool TimeBudgetExpired()
{
    return BSPrecisionTimer::GetTimer() - Explosion_DebrisTimer.iStart > Explosion_DebrisTimer.iLimit;
}

// Q14: a point scaled by a factor in SIMD, as a new point
inline AlignedPoint3A Scale(__m128 arPoint, float afScale)
{
    AlignedPoint3A kResult;
    kResult = _mm_mul_ps(arPoint, _mm_set_ps1(afScale));
    return kResult;
}

// Q14: the negated point in SIMD, as a new point
inline AlignedPoint3A Negate(const NiPoint3A& arPoint)
{
    AlignedPoint3A kResult;
    kResult = _mm_sub_ps(_mm_setzero_ps(), arPoint);
    return kResult;
}

// Q14: the length of a point, zero when it is infinite
inline __m128 GetLength(const NiPoint3A& arPoint)
{
    __m128 vLength = DirectX::XMVector3Length(arPoint);
    return _mm_and_ps(_mm_cmpneq_ps(vLength, DirectX_g_XMInfinity), vLength);
}

// Q14: the unit vector of a point, and its length, both zero when the length is zero or infinite
inline AlignedPoint3A GetUnitized(const NiPoint3A& arPoint, float& arfLength)
{
    __m128 vValue = arPoint;
    __m128 vLengthSq = _mm_mul_ps(vValue, vValue);
    __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 vLength = _mm_sqrt_ps(vLengthSq);
    vValue = _mm_div_ps(vValue, vLength);
    __m128 vZeroMask = _mm_setzero_ps();
    vZeroMask = _mm_cmpneq_ps(vZeroMask, vLength);
    vLengthSq = _mm_cmpneq_ps(vLength, DirectX_g_XMInfinity);
    vValue = _mm_and_ps(vValue, vZeroMask);
    vLength = _mm_and_ps(vLength, vLengthSq);
    vValue = _mm_and_ps(vValue, vLengthSq);
    AlignedPoint3A kResult;
    kResult = vValue;
    arfLength = _mm_cvtss_f32(vLength);
    return kResult;
}

// Q14: a matrix row read as one SIMD value
inline __m128 LoadRow(const NiPoint4& arRow)
{
    return _mm_load_ps(arRow.m_pt);
}

// Q14: the z rotation as NiMatrix3::MakeZRotation builds it: the steps of DirectXMath's z rotation of the negated angle,
// the first two rows built in a matrix and the third row the identity's z row
inline void MakeZRotation(NiMatrix3& arMatrix, float afAngle)
{
    float fSin;
    float fCos;
    DirectX::XMScalarSinCos(&fSin, &fCos, -afAngle);
    __m128 vSin = _mm_set_ss(fSin);
    __m128 vCos = _mm_set_ss(fCos);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    DirectX::XMMATRIX kRotation;
    kRotation.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DirectX::g_XMNegateX);
    kRotation.r[1] = vCos;
    _mm_store_ps(arMatrix.m_pEntry[0].m_pt, kRotation.r[0]);
    _mm_store_ps(arMatrix.m_pEntry[1].m_pt, kRotation.r[1]);
    _mm_store_ps(arMatrix.m_pEntry[2].m_pt, DirectX::g_XMIdentityR2);
}

// Q14: a row times the three rows of a matrix
inline __m128 MultiplyRow(const NiPoint4& arRow, __m128 aEntry0, __m128 aEntry1, __m128 aEntry2)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(LoadRow(arRow), LoadRow(arRow), _MM_SHUFFLE(0, 0, 0, 0)), aEntry0), _mm_mul_ps(_mm_shuffle_ps(LoadRow(arRow), LoadRow(arRow), _MM_SHUFFLE(1, 1, 1, 1)), aEntry1)), _mm_mul_ps(_mm_shuffle_ps(LoadRow(arRow), LoadRow(arRow), _MM_SHUFFLE(2, 2, 2, 2)), aEntry2));
}

// Q14: the product: each row of mat times the three rows of this matrix, the first row summed in place in the result
inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
    const __m128 mEntry0 = LoadRow(m_pEntry[0]);
    const __m128 mEntry1 = LoadRow(m_pEntry[1]);
    const __m128 mEntry2 = LoadRow(m_pEntry[2]);
    const __m128 aEntry0 = LoadRow(mat.m_pEntry[0]);
    NiMatrix3 kResult;
    _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_mul_ps(_mm_shuffle_ps(aEntry0, aEntry0, _MM_SHUFFLE(0, 0, 0, 0)), mEntry0));
    _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(LoadRow(kResult.m_pEntry[0]), _mm_mul_ps(_mm_shuffle_ps(aEntry0, aEntry0, _MM_SHUFFLE(1, 1, 1, 1)), mEntry1)), _mm_mul_ps(_mm_shuffle_ps(aEntry0, aEntry0, _MM_SHUFFLE(2, 2, 2, 2)), mEntry2)));
    _mm_store_ps(kResult.m_pEntry[1].m_pt, MultiplyRow(mat.m_pEntry[1], mEntry0, mEntry1, mEntry2));
    _mm_store_ps(kResult.m_pEntry[2].m_pt, MultiplyRow(mat.m_pEntry[2], mEntry0, mEntry1, mEntry2));
    return kResult;
}

// src: PC_PDB_2019 (Explosion: the collector, the frame count, the closest point and normal and the flags at their offsets)
class Explosion : public TESObjectREFR
{
public:
    void ApplyForces();
    void ProcessTargets();
    void ApplyImpactDecals();

    // Q14: one bit of the explosion's flags
    bool GetFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    hknpClosestUniqueBodyIdHitCollector Collector;   // 0x110
    uint64_t Collector_m_hits_m_data;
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
    uint64_t Collector_spLatentWorld_m_pntr;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t hExplosionDBHandle_pEntry;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t TargetList_m_item;
    uint64_t TargetList_m_pkNext;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t spLight_m_pObject;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t spActorCause_pPtr;
    uint64_t pCaster;
    uint64_t WeaponSource_pObject;
    uint64_t WeaponSource_spInstanceData_pPtr;
    int iFrameCount;                 // 0x5c0
    int unk5c4;
    uint64_t unk5c8;
    AlignedPoint3A ClosestPoint;          // 0x5d0
    NiPoint3A ClosestPointNormal;    // 0x5e0
    float fCalculatedDamage;         // 0x5f0
    float fScale;                    // 0x5f4
    unsigned int uiFlags;            // 0x5f8
};

// src: PC_PDB_2019 0x140fae490
void Explosion::ApplyImpactDecals()
{
    if (iFrameCount > 0 && GetFlag(2) && !GetFlag(3))
        ApplyForces();
    if (pParentCell && GetFlag(1) && !GetFlag(0))
    {
        bool bDone = false;
        uiFlags |= 1;
        bhkWorld* pWorld = pParentCell->GetHavokWorld();
        StartTimeBudget(fDebrisDecalTimer.Float());
        hknpBSWorld* pNpWorld = pWorld->pWorld;
        for (int i = 0; !TimeBudgetExpired() && !bDone && i < Collector.getNumHits(); ++i)
        {
            const hknpCollisionResult& rResult = Collector.getHits()[i];
            NiAVObject* pObject = bhkUtilFunctions::GetAVObjectFromBodyID(*pNpWorld, rResult.m_hitBodyInfo.m_bodyId);
            NiPointer<TESObjectREFR> spRef = TESObjectREFR::FindReferenceFor3D(pObject);
            bool bFilterGroup7 = static_cast<unsigned short>(pNpWorld->getBody(rResult.m_hitBodyInfo.m_bodyId).m_collisionFilterInfo >> 16) == 7;
            float fSize;
            if (spRef)
                fSize = TESObjectREFR_GetModelBoundSize(spRef);
            else if (pObject)
                fSize = pObject->fWorldBoundRadius;
            else
                fSize = 0.0f;
            if (pObject && bFilterGroup7 && fSize == 0.0f)
                fSize = fExplosionDecalMinObjectSize.Float() + 1.0f;
            if (fSize > fExplosionDecalMinObjectSize.Float())
            {
                if (!spRef || (!AsActor(spRef) && !spRef->UnnamedSlot180() && !spRef->GetAsProjectile() && !TESObjectREFR_IsHazard(spRef)))
                {
                    AlignedPoint3A contactPoint(_mm_mul_ps(rResult.m_position.m_quad, vHk2BSScaleSC_Explosion));
                    AlignedPoint3A contactNormal(rResult.m_normal.m_quad);
                    hknpAllHitsCollector pickCollector;
                    AlignedPoint3A origin = data.Location;
                    AlignedPoint3A pickDir = Scale(contactPoint - origin, 2.0f);
                    if (_mm_cvtss_f32(GetLength(pickDir)) < 1.0f)
                    {
                        origin -= Scale(contactNormal, 16.0f);
                        pickDir = Scale(contactNormal, 32.0f);
                    }
                    float pickLength;
                    AlignedPoint3A kUnitDir = GetUnitized(pickDir, pickLength);
                    bhkPickData pd(CFilter(0x6002d), origin, kUnitDir, pickLength);
                    pd.pnpCollector = &pickCollector;
                    pd.eCollectorType = bhkPickData::COLLECTOR_ALL_HITS;
                    NiPoint3 pickNormal = NiPoint3::ZERO;
                    unsigned int uiMaterial = 0;
                    bool bFound = false;
                    if (pParentCell->GetHavokWorld() && pParentCell->GetHavokWorld()->PickObject(pd))
                    {
                        bool bStop = false;
                        for (int j = 0; !bFound && !bStop && j < pickCollector.getNumHits(); ++j)
                        {
                            const hknpCollisionResult& rHit = pickCollector.getHits()[j];
                            NiAVObject* pHitObject = pd.GetNiAVObject(static_cast<const hknpRayCastQueryResult&>(rHit));
                            NiPointer<TESObjectREFR> spHitRef = TESObjectREFR::FindReferenceFor3D(pHitObject);
                            if (pObject == pHitObject)
                            {
                                bFound = true;
                                pickNormal.x = rHit.m_normal.getComponent(0).getReal();
                                pickNormal.y = rHit.m_normal.getComponent(1).getReal();
                                pickNormal.z = rHit.m_normal.getComponent(2).getReal();
                                if (bhkUtilFunctions::IsRaycastResultBackfaceHit(static_cast<const hknpRayCastQueryResult&>(rHit), *pParentCell->GetHavokWorld()))
                                {
                                    pickNormal.x *= -1.0f;
                                    pickNormal.y *= -1.0f;
                                    pickNormal.z *= -1.0f;
                                }
                                const hknpBody& rBody = pParentCell->GetHavokWorld()->pWorld->getBody(rHit.m_hitBodyInfo.m_bodyId);
                                uiMaterial = bhkUtilFunctions::GetMaterialForShape(rBody.m_shape, rHit.m_hitBodyInfo.m_shapeKey);
                            }
                            else if (!spHitRef || !AsActor(spHitRef))
                            {
                                bStop = true;
                            }
                        }
                    }
                    if (bFound)
                    {
                        // Q14: assigned as one SIMD value
                        ClosestPoint = static_cast<__m128>(contactPoint);
                        if (NiPoint3::ZERO == ClosestPointNormal)
                        {
                            if (pickNormal != NiPoint3::ZERO && pickNormal.IsOk())
                                ClosestPointNormal = pickNormal;
                            else
                                ClosestPointNormal = contactNormal;
                        }
                        bDone = true;
                        BGSMaterialType* pMaterial = BGSMaterialType::GetMaterialFromID(uiMaterial);
                        BGSExplosion* pExplosion = reinterpret_cast<BGSExplosion*>(data.pObjectReference);
                        if (pExplosion->pImpactDataSet && pMaterial)
                        {
                            BGSImpactData* pImpact = pExplosion->pImpactDataSet->GetImpactData(pMaterial);
                            if (pImpact)
                            {
                                bool bVisible = true;
                                if (Main_iSceneIsComplex || !PointInFrustum(contactPoint, Main_WorldRootCamera(), 32.0f))
                                    bVisible = false;
                                BGSTextureSet* pTexSet = pImpact->pDecalTextureSet;
                                if (pTexSet)
                                {
                                    hknpUniqueBodyIdHitCollector collector;
                                    float fDecalSize = BSRandom::Float(pImpact->DData.fDecalMinWidth, pImpact->DData.fDecalMaxWidth);
                                    if (!(S19_Explosion & 1))
                                    {
                                        S19_Explosion |= 1;
                                        customDecalCollision_Explosion = DecalCaster::GenerateDecalLayerCollisions(DecalCaster::CUSTOM_PICK_DEFAULT, true);
                                    }
                                    DecalCaster::GetPenetrations(pWorld, contactPoint, fDecalSize, collector, customDecalCollision_Explosion);
                                    NiMatrix3 rot;
                                    BSUtilities::GetRotationZToVectorTranspose(Negate(ClosestPointNormal), rot);
                                    NiMatrix3 kzrot;
                                    MakeZRotation(kzrot, BSRandom::FloatTwoPi());
                                    rot = rot * kzrot;
                                    int iSubTex = BSRandom::Int(0, 4);
                                    for (int k = 0; !TimeBudgetExpired() && k < collector.m_hits.getSize(); ++k)
                                    {
                                        const hknpCollisionResult& rDecalHit = collector.m_hits[k];
                                        const hknpBody& rDecalBody = pWorld->pWorld->getBody(rDecalHit.m_hitBodyInfo.m_bodyId);
                                        bool bFilterGroup1 = CFilter(rDecalBody.m_collisionFilterInfo).GetGroup() == 1;
                                        if (bhkUtilFunctions::GetMaterialForShape(rDecalBody.m_shape, rDecalHit.m_hitBodyInfo.m_shapeKey) == uiMaterial || bFilterGroup7)
                                        {
                                            bhkNPCollisionObject* pCollisionObject = reinterpret_cast<bhkNPCollisionObject*>(rDecalBody.m_userData);
                                            NiAVObject* pDecalObject = pCollisionObject ? pCollisionObject->pSceneObject : 0;
                                            NiPointer<TESObjectREFR> spDecalRef = TESObjectREFR::FindReferenceFor3D(pDecalObject);
                                            if (!bFilterGroup1 && CFilter(rDecalBody.m_collisionFilterInfo).GetGroup() != 7 && (!spDecalRef || !BGSDecalManager::IsValidDecalImpact(spDecalRef)))
                                                continue;
                                            bool bDynamic = (pCollisionObject && !pCollisionObject->IsBodyStatic()) ||
                                                (spDecalRef && spDecalRef->GetLoadedFlag(13));
                                            TESObjectCELL* pCell = tes->GetCellForPoint(contactPoint);
                                            DECAL_CREATION_DATA data;
                                            data.pOrigin = ClosestPoint;
                                            data.fDecalWidth = fDecalSize;
                                            data.fDecalHeight = fDecalSize;
                                            data.pDirection = Negate(ClosestPointNormal);
                                            data.fDecalDepth = pImpact->DData.fDepth;
                                            data.spAVObj = bDynamic ? pDecalObject : 0;
                                            data.pTexSet = pTexSet;
                                            data.kProjection = rot;
                                            data.pTexSet2 = pImpact->pDecalTextureSet2;
                                            data.fParallaxOcclusionScale = pImpact->DData.fParallaxScale;
                                            data.cSubTex = (pImpact->DData.cFlags & 8) ? 0xff : static_cast<unsigned char>(iSubTex);
                                            data.fSpecular = pImpact->DData.fShininess;
                                            data.fDecalEpsilon = pImpact->fAngleThreshold;
                                            data.bDynamic = bDynamic;
                                            data.bAlphaBlending = (pImpact->DData.cFlags >> 1) & 1;
                                            data.bAlphaTesting = (pImpact->DData.cFlags >> 2) & 1;
                                            data.bMultiplicativeBlending = (pImpact->DData.cFlags >> 4) & 1;
                                            data.bParallaxOcclusionShadows = pImpact->DData.cFlags & 1;
                                            data.ucParallaxOcclusionMaxPasses = pImpact->DData.cParallaxPasses;
                                            data.kVertexColor = NiColor(pImpact->DData.ucColorR * (1.0f / 255.0f), pImpact->DData.ucColorG * (1.0f / 255.0f),
                                                pImpact->DData.ucColorB * (1.0f / 255.0f));
                                            pCell->AddDecal(data, false);
                                        }
                                    }
                                }
                                if (bVisible && !GetFlag(5))
                                {
                                    const char* pModel = pImpact->Model.GetModel();
                                    if (pModel && *pModel)
                                    {
                                        AlignedPoint3A impactEffectVector;
                                        AlignedPoint3A projectileMovement(data.Location - ClosestPoint);
                                        BGSImpactData::CalculateOrientationVector(pImpact->eOrient, projectileMovement, ClosestPointNormal, false, impactEffectVector);
                                        BSTempEffectParticle::Spawn(pParentCell, pImpact->fEffectDuration, pModel, impactEffectVector, contactPoint, 1.0f, 7, 0);
                                    }
                                }
                                BGSImpactManager::ImpactSoundData soundData;
                                soundData.pImpactData = pImpact;
                                soundData.pLocation = &contactPoint;
                                soundData.pObject = 0;
                                soundData.pSound1 = 0;
                                soundData.pSound2 = 0;
                                soundData.bPlaySound1 = true;
                                soundData.bPlaySound2 = true;
                                soundData.bSwapSounds = false;
                                soundData.pUnk30 = 0;
                                BGSImpactManager::ImpactSoundDebugData debugData;
                                BSTSingletonSDMBase_pinstanceS_BGSImpactManager->PlayImpactDataSounds(soundData, debugData);
                            }
                        }
                    }
                }
            }
        }
        if (GetFlag(1) && !GetFlag(2))
            ProcessTargets();
    }
}
