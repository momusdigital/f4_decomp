// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "havok_base.h"
#include <intrin.h>
#include "Setting.h"
#include "BSPointerHandle.h"
#include <float.h>
#include "NiPoint3A.h"
#include "types/BSGeometry.h"
#include "types/TESObjectLAND.h"
#include "NiAVObject.h"
#include "types/NiNode.h"
#include "types/NiFogProperty.h"
#include "types/TESRegion.h"
#include "types/Sky.h"
#include "types/ImageSpaceModifierInstance.h"
#include "types/GridCell.h"
#include "types/GridCellArray.h"
#include "types/TESObjectCELL.h"
#include "TESObjectREFR.h"

// @f4 0x1400fa0a0  shared/fileio/TES.cpp:7231
namespace ns_TES_GetLandNormal {
class TES;
extern "C" {
extern float real_3f800000;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
}

struct Position_1400fa0a0
{
    float x;
    float y;
};



extern "C" {
TESObjectCELL* TES_GetGridCellCell(void* context, int gridX, int gridY, void* tag);
void* TESObjectCELL_GetLand(TESObjectCELL* cell);
bool TESObjectLAND_GetLandNormal_TESLand(void* object, Position_1400fa0a0* position, NiPoint3* point, void* tag);
}

static inline float floorFloat_1400fa0a0(float value)
{
    float whole = (float)(int)value;
    float fraction = value - whole;
    if (fraction >= 0.0f)
    {
    }
    else
    {
        whole -= real_3f800000;
    }
    return whole;
}

bool TES_GetLandNormal(TES* context, Position_1400fa0a0* aCoord, NiPoint3& aNormal, void* aFaceNormal)
{
    int gridX = (int)floorFloat_1400fa0a0(aCoord->x) >> 12;
    int gridY = (int)floorFloat_1400fa0a0(aCoord->y) >> 12;

    aNormal.x = NiPoint3_ZERO;
    aNormal.y = NiPoint3_ZERO_y;
    aNormal.z = 1.0f;

    TESObjectCELL* cell = TES_GetGridCellCell(context, gridX, gridY, aFaceNormal);
    if (cell != 0)
    {
        uint32_t kind = cell->cCellState;
        if (kind >= 3 && kind <= 8)
        {
            void* object = TESObjectCELL_GetLand(cell);
            return TESObjectLAND_GetLandNormal_TESLand(object, aCoord, &aNormal, aFaceNormal);
        }
    }
    return false;
}
}   // namespace ns_TES_GetLandNormal

// @f4 0x1400fa190  shared/fileio/TES.cpp:7256
// addr: 0x1400fa190
// src: reasoned name (looks up the land color at a world position)

extern float real_3f800000;

extern "C" void* TES_GetGridCellCell(void* rcx, int edx, int r8d);
extern "C" void* TESObjectCELL_GetLand(void* rcx);
extern "C" bool TESObjectLAND_GetLandColor_NiPoint3(void* rcx, void* rdx, void* r8);

bool TES_GetLandColorAtPosition(void* self, float* acoord, void* acolor)
{
    float x = acoord[0];
    float one = real_3f800000;
    int xi = (int)x;
    float xf = (float)xi;
    float frac = x - xf;
    if (!(frac >= 0.0f)) {
        xf = xf - one;
    }
    int cellX = (int)xf;
    cellX = cellX >> 12;

    float y = acoord[1];
    int yi = (int)y;
    float yf = (float)yi;
    float yfrac = y - yf;
    if (!(yfrac >= 0.0f)) {
        yf = yf - one;
    }
    int cellY = (int)yf;
    cellY = cellY >> 12;

    void* result = TES_GetGridCellCell(self, cellX, cellY);
    if (result != 0) {
        int b = ((unsigned char*)result)[0x44];
        if (b >= 3 && b <= 8) {
            void* obj = TESObjectCELL_GetLand(result);
            return TESObjectLAND_GetLandColor_NiPoint3(obj, acoord, acolor);
        }
    }

    return false;
}

// @f4 0x1400fa240  shared/fileio/TES.cpp:7278
namespace ns_TES_GetLandGeometry {
struct TESObjectCELL { uint8_t pad[0x44]; uint8_t kind; };
extern "C" float real_3f800000;
extern "C" TESObjectCELL* TES_GetGridCellCell(void* self, int x, int y);
extern "C" TESObjectLAND* TESObjectCELL_GetLand(TESObjectCELL* self);
extern "C" BSGeometry* TESObjectLAND_GetGeometry_NiPoint3(TESObjectLAND* self, const NiPoint3& coord);
    struct TES { uint8_t pad[312];
    BSGeometry* GetLandGeometry(const NiPoint3& coord);
};

BSGeometry* TES::GetLandGeometry(const NiPoint3& acoord)
{
    float fx = acoord.x;
    float tx = (float)(int)fx;
    float fracx = fx - tx;
    int ix;
    if (fracx >= 0.0f) ix = (int)tx; else ix = (int)(tx - real_3f800000);
    int cx = ix >> 12;
    float fy = acoord.y;
    float ty = (float)(int)fy;
    float fracy = fy - ty;
    int iy;
    if (fracy >= 0.0f) iy = (int)ty; else iy = (int)(ty - real_3f800000);
    int cy = iy >> 12;
    TESObjectCELL* cell = TES_GetGridCellCell(this, cx, cy);
    if (!cell) goto done;
    uint32_t k = cell->kind;
    if (k < 3 || k > 8) goto done;
    TESObjectLAND* land = TESObjectCELL_GetLand(cell);
    return TESObjectLAND_GetGeometry_NiPoint3(land, acoord);
done:
    return nullptr;
}
}   // namespace ns_TES_GetLandGeometry

// @f4 0x1400fa3f0  shared/fileio/TES.cpp:7341
void* TES_GetLandTexture(void);
void TESLandTexture_GetHavokMaterialType(void*);

void TES_GetLandMaterialType(void)
{
    void* result = TES_GetLandTexture();
    if (result != 0)
    {
        TESLandTexture_GetHavokMaterialType(result);
    }
}

// @f4 0x1400fa420  shared/fileio/TES.cpp:7356
struct ValueProvider;
struct ValueProviderOwner;
extern ValueProvider* TES_GetLandTexture(ValueProviderOwner* owner);
extern float TESLandTexture_GetHavokFrictionValue(ValueProvider* provider);
extern const float real_3e99999a;

// src: reasoned name; reads the available provider or returns the shared default value.
float QueryPrimaryValueOrDefault(ValueProviderOwner* owner)
{
    ValueProvider* provider = TES_GetLandTexture(owner);
    if (provider)
        return TESLandTexture_GetHavokFrictionValue(provider);
    return real_3e99999a;
}

// @f4 0x1400fa450  shared/fileio/TES.cpp:7370
struct ValueProvider;
struct ValueProviderOwner;
extern ValueProvider* TES_GetLandTexture(ValueProviderOwner* owner);
extern float TESLandTexture_GetHavokRestitutionValue(ValueProvider* provider);
extern const float real_3e99999a;

// src: reasoned name; reads the available provider or returns the shared default value.
float QuerySecondaryValueOrDefault(ValueProviderOwner* owner)
{
    ValueProvider* provider = TES_GetLandTexture(owner);
    if (provider)
        return TESLandTexture_GetHavokRestitutionValue(provider);
    return real_3e99999a;
}

// @f4 0x1400fa880  shared/fileio/TES.cpp:7431
namespace ns_TES_GetMaterialType {


struct GridCell
{
    TESObjectCELL* database;
};

struct GlobalManager_1400fa880
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    GridCellArray* provider;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    TESObjectCELL* database;
};

struct bhkPickData
{
    uint64_t npCastQuery_m_filter;
    uint64_t unk08;
    uint64_t npCastQuery_m_filterData_m_userData;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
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
    uint64_t npResult_m_queryBodyInfo_m_shapeUserData;
    uint64_t unka0;
    uint32_t npResult_m_hitBodyInfo_m_shapeKey;
    uint32_t npResult_m_hitBodyInfo_m_shapeCollisionFilterInfo;
    uint64_t npResult_m_hitBodyInfo_m_shapeUserData;
    uint64_t unkB8;
    hkReferencedObject* spCastWorld;
    uint64_t CustomCollideLayers;
    uint64_t pnpCollector;
    uint64_t padD8;
};

class hknpShape;
struct hknpBody
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    hknpShape* m_shape;
};

extern float fGetMaterialPickHeightOffset_uValue_str;
extern uint32_t uGridsToLoad_uValue_str;
extern GlobalManager_1400fa880* tes_2;

void bhkPickData_ctor_NiPoint3(bhkPickData* result, uint32_t flags, const NiPoint3* upper, const NiPoint3* lower);
GridCell* GridCellArray_Get(GridCellArray* provider, uint32_t first, uint32_t second);
void* TESObjectCELL_Pick(TESObjectCELL* database, bhkPickData* query);
hknpBody* bhkPickData_GetBody(bhkPickData* query);
uint32_t bhkUtilFunctions_GetMaterialForShape(void* context, uint32_t value);

class TES
{
public:
    // src: PC_PDB_2019 0x1400fa880
    unsigned int GetMaterialType(const NiPoint3& arCoord);
};

unsigned int TES::GetMaterialType(const NiPoint3& arCoord)
{
    uint32_t result = 0;
    NiPoint3 corners[2];
    bhkPickData pickData;

    corners[1].x = arCoord.x;
    corners[1].y = arCoord.y;
    corners[1].z = arCoord.z - fGetMaterialPickHeightOffset_uValue_str;
    corners[0].x = arCoord.x;
    corners[0].y = arCoord.y;
    corners[0].z = arCoord.z + fGetMaterialPickHeightOffset_uValue_str;

    bhkPickData_ctor_NiPoint3(&pickData, 0x60000, &corners[0], &corners[1]);

    GlobalManager_1400fa880* manager = tes_2;
    pickData.CustomCollideLayers = 0x20006;

    TESObjectCELL* database = manager->database;
    if (!database)
    {
        uint32_t count = uGridsToLoad_uValue_str >> 1;
        GridCell* instance = GridCellArray_Get(manager->provider, count, count);
        database = instance->database;
    }
    if (database)
    {
        if (TESObjectCELL_Pick(database, &pickData))
        {
            hknpBody* lookup = bhkPickData_GetBody(&pickData);
            result = bhkUtilFunctions_GetMaterialForShape(lookup->m_shape, pickData.npResult_m_hitBodyInfo_m_shapeKey);
        }
    }

    hkReferencedObject* target = pickData.spCastWorld;
    if (target)
        target->removeReference();

    return result;
}
}   // namespace ns_TES_GetMaterialType

// @f4 0x1400fa9b0  shared/fileio/TES.cpp:7454
int TES_GetMaterialType(void* a);
void* BGSMaterialType_GetMaterialFromID(int value);

void* TES_GetMaterial(void* a)
{
    int value = TES_GetMaterialType(a);
    if (value != 0)
    {
        return BGSMaterialType_GetMaterialFromID(value);
    }
    return 0;
}

// @f4 0x1400faa70  shared/fileio/TES.cpp:2234
extern "C" {
int32_t Actor_GetDesiredProcessLevel(void* object);
void Actor_ChangeProcessLevel_bool(void* object, void** result, uint32_t first, uint32_t second);
}

// src: reasoned name
void ProcessType41ObjectWithLowCount(void*, uint8_t* object)
{
    if (object) {
        uint8_t* typedObject = object[0x1a] == 0x41 ? object : 0;
        if (typedObject && Actor_GetDesiredProcessLevel(typedObject) <= 1) {
            void* result;
            Actor_ChangeProcessLevel_bool(typedObject, &result, 0, 0);
        }
    }
}

// @f4 0x1400faac0  shared/fileio/TES.cpp:2257
namespace ns_TES_AttachModel {
// src: PC_PDB_2019 0x1400faac0

class TESObjectCELL;
class Actor;

class TESForm {
public:
    virtual void TESFormSlot000();
    virtual void TESFormSlot001();
    virtual void TESFormSlot002();
    virtual void TESFormSlot003();
    virtual void TESFormSlot004();
    virtual void TESFormSlot005();
    virtual void TESFormSlot006();
    virtual void TESFormSlot007();
    virtual void TESFormSlot008();
    virtual void TESFormSlot009();
    virtual void TESFormSlot00a();
    virtual void TESFormSlot00b();
    virtual void TESFormSlot00c();
    virtual void TESFormSlot00d();
    virtual void TESFormSlot00e();
    virtual void TESFormSlot00f();
    virtual void TESFormSlot010();
    virtual void TESFormSlot011();
    virtual void TESFormSlot012();
    virtual void TESFormSlot013();
    virtual void TESFormSlot014();
    virtual void TESFormSlot015();
    virtual void TESFormSlot016();
    virtual void TESFormSlot017();
    virtual void TESFormSlot018();
    virtual void TESFormSlot019();
    virtual void TESFormSlot01a();
    virtual void TESFormSlot01b();
    virtual void TESFormSlot01c();
    virtual void TESFormSlot01d();
    virtual void TESFormSlot01e();
    virtual void TESFormSlot01f();
    virtual void TESFormSlot020();
    virtual void TESFormSlot021();
    virtual void TESFormSlot022();
    virtual void TESFormSlot023();
    virtual void TESFormSlot024();
    virtual void TESFormSlot025();
    virtual void TESFormSlot026();
    virtual void TESFormSlot027();
    virtual void TESFormSlot028();
    virtual void TESFormSlot029();
    virtual void TESFormSlot02a();
    virtual void TESFormSlot02b();
    virtual void TESFormSlot02c();
    virtual void TESFormSlot02d();
    virtual void TESFormSlot02e();
    virtual void TESFormSlot02f();
    virtual void TESFormSlot030();
    virtual void TESFormSlot031();
    virtual void TESFormSlot032();
    virtual void TESFormSlot033();
    virtual void TESFormSlot034();
    virtual void TESFormSlot035();
    virtual void TESFormSlot036();
    virtual void TESFormSlot037();
    virtual void TESFormSlot038();
    virtual void TESFormSlot039();
    virtual void TESFormSlot03a();
    virtual void TESFormSlot03b();
    virtual void TESFormSlot03c();
    virtual void TESFormSlot03d();
    virtual void TESFormSlot03e();
    virtual void TESFormSlot03f();
    virtual void TESFormSlot040();
    virtual void TESFormSlot041();
    virtual void TESFormSlot042();
    virtual void TESFormSlot043();
    virtual void TESFormSlot044();
    virtual void TESFormSlot045();
    virtual void TESFormSlot046();
    virtual void TESFormSlot047();
    virtual void TESFormSlot048();
    virtual void TESFormSlot049();
    virtual void TESFormSlot04a();
    virtual void TESFormSlot04b();
    virtual void TESFormSlot04c();
    virtual void TESFormSlot04d();
    virtual void TESFormSlot04e();
    virtual void TESFormSlot04f();
    virtual void TESFormSlot050();
    virtual void TESFormSlot051();
    virtual void TESFormSlot052();
    virtual void TESFormSlot053();
    virtual void TESFormSlot054();
    virtual void TESFormSlot055();
    virtual void TESFormSlot056();
    virtual void TESFormSlot057();
    virtual void TESFormSlot058();
    virtual void TESFormSlot059();
    virtual void TESFormSlot05a();
    virtual void TESFormSlot05b();
    virtual void TESFormSlot05c();
    virtual void TESFormSlot05d();
    virtual void TESFormSlot05e();
    virtual void TESFormSlot05f();
    virtual void TESFormSlot060();
    virtual void TESFormSlot061();
    virtual void TESFormSlot062();
    virtual void TESFormSlot063();
    virtual void TESFormSlot064();
    virtual void TESFormSlot065();
    virtual void TESFormSlot066();
    virtual void TESFormSlot067();
    virtual void TESFormSlot068();
    virtual void TESFormSlot069();
    virtual void TESFormSlot06a();
    virtual void TESFormSlot06b();
    virtual void TESFormSlot06c();
    virtual void TESFormSlot06d();
    virtual void TESFormSlot06e();
    virtual void TESFormSlot06f();
    virtual void TESFormSlot070();
    virtual void TESFormSlot071();
    virtual void TESFormSlot072();
    virtual void TESFormSlot073();
    virtual void TESFormSlot074();
    virtual void TESFormSlot075();
    virtual void TESFormSlot076();
    virtual void TESFormSlot077();
    virtual void TESFormSlot078();
    virtual void TESFormSlot079();
    virtual void TESFormSlot07a();
    virtual void TESFormSlot07b();
    virtual void TESFormSlot07c();
    virtual void TESFormSlot07d();
    virtual void TESFormSlot07e();
    virtual void TESFormSlot07f();
    virtual void TESFormSlot080();
    virtual void TESFormSlot081();
    virtual void TESFormSlot082();
    virtual void TESFormSlot083();
    virtual void TESFormSlot084();
    virtual void TESFormSlot085();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void TESObjectREFRSlot087();
    virtual void TESObjectREFRSlot088();
    virtual void TESObjectREFRSlot089();
    virtual void TESObjectREFRSlot08a();
    virtual void TESObjectREFRSlot08b();
    virtual void TESObjectREFRSlot08c();
    virtual void TESObjectREFRSlot08d();
    virtual void TESObjectREFRSlot08e();
    virtual void TESObjectREFRSlot08f();
    virtual void TESObjectREFRSlot090();
    virtual void TESObjectREFRSlot091();
    virtual void TESObjectREFRSlot092();
    virtual void TESObjectREFRSlot093();
    virtual void TESObjectREFRSlot094();
    virtual void TESObjectREFRSlot095();
    virtual void TESObjectREFRSlot096();
    virtual void TESObjectREFRSlot097();
    virtual void TESObjectREFRSlot098();
    virtual void TESObjectREFRSlot099();
    virtual void TESObjectREFRSlot09a();
    virtual void TESObjectREFRSlot09b();
    virtual void TESObjectREFRSlot09c();
    virtual void TESObjectREFRSlot09d();
    virtual void TESObjectREFRSlot09e();
    virtual void TESObjectREFRSlot09f();
    virtual void TESObjectREFRSlot0a0();
    virtual void TESObjectREFRSlot0a1();
    virtual void TESObjectREFRSlot0a2();
    virtual void TESObjectREFRSlot0a3();
    virtual void TESObjectREFRSlot0a4();
    virtual void TESObjectREFRSlot0a5();
    virtual void TESObjectREFRSlot0a6();
    virtual void TESObjectREFRSlot0a7();
    virtual void TESObjectREFRSlot0a8();
    virtual void TESObjectREFRSlot0a9();
    virtual void TESObjectREFRSlot0aa();
    virtual void TESObjectREFRSlot0ab();
    virtual void TESObjectREFRSlot0ac();
    virtual void TESObjectREFRSlot0ad();
    virtual void TESObjectREFRSlot0ae();
    virtual void TESObjectREFRSlot0af();
    virtual void TESObjectREFRSlot0b0();
    virtual void TESObjectREFRSlot0b1();
    virtual void TESObjectREFRSlot0b2();
    virtual void TESObjectREFRSlot0b3();
    virtual void TESObjectREFRSlot0b4();
    virtual void TESObjectREFRSlot0b5();
    virtual void TESObjectREFRSlot0b6();
    virtual void TESObjectREFRSlot0b7();
    virtual void TESObjectREFRSlot0b8();
    virtual void TESObjectREFRSlot0b9();
    virtual void TESObjectREFRSlot0ba();
    virtual void TESObjectREFRSlot0bb();
    virtual void TESObjectREFRSlot0bc();
    virtual void TESObjectREFRSlot0bd();
    virtual void TESObjectREFRSlot0be();
    virtual void TESObjectREFRSlot0bf();
    virtual void TESObjectREFRSlot0c0();
    virtual void TESObjectREFRSlot0c1();
    virtual void TESObjectREFRSlot0c2();
    virtual void TESObjectREFRSlot0c3();
    virtual void TESObjectREFRSlot0c4();
    virtual void TESObjectREFRSlot0c5();
    virtual void TESObjectREFRSlot0c6();
    virtual void TESObjectREFRSlot0c7();
    virtual void TESObjectREFRSlot0c8();
    virtual void TESObjectREFRSlot0c9();
    virtual void TESObjectREFRSlot0ca();
    virtual void TESObjectREFRSlot0cb();
    virtual void TESObjectREFRSlot0cc();
    virtual void TESObjectREFRSlot0cd();
    virtual void TESObjectREFRSlot0ce();
    virtual void TESObjectREFRSlot0cf();
    virtual void TESObjectREFRSlot0d0();
    virtual void TESObjectREFRSlot0d1();
    virtual void TESObjectREFRSlot0d2();
    virtual void TESObjectREFRSlot0d3();
    virtual void TESObjectREFRSlot0d4();
    virtual void TESObjectREFRSlot0d5();
    virtual void TESObjectREFRSlot0d6();
    virtual void TESObjectREFRSlot0d7();
    virtual void TESObjectREFRSlot0d8();
    virtual void TESObjectREFRSlot0d9();
    virtual void TESObjectREFRSlot0da();
    virtual void TESObjectREFRSlot0db();
    virtual void TESObjectREFRSlot0dc();
    virtual void TESObjectREFRSlot0dd();
    virtual void TESObjectREFRSlot0de();
    virtual void TESObjectREFRSlot0df();
    virtual void TESObjectREFRSlot0e0();
    virtual void TESObjectREFRSlot0e1();
    virtual void TESObjectREFRSlot0e2();
    virtual void TESObjectREFRSlot0e3();
    virtual void TESObjectREFRSlot0e4();
    virtual void TESObjectREFRSlot0e5();
    virtual void TESObjectREFRSlot0e6();
    virtual void TESObjectREFRSlot0e7();
    virtual void TESObjectREFRSlot0e8();
    virtual void TESObjectREFRSlot0e9();
    virtual void TESObjectREFRSlot0ea();
    virtual void TESObjectREFRSlot0eb();
    virtual void TESObjectREFRSlot0ec();
    virtual void TESObjectREFRSlot0ed();
    virtual void TESObjectREFRSlot0ee();
    virtual void TESObjectREFRSlot0ef();
    virtual void TESObjectREFRSlot0f0();
    virtual void TESObjectREFRSlot0f1();
    virtual void TESObjectREFRSlot0f2();
    virtual void TESObjectREFRSlot0f3();
    virtual void TESObjectREFRSlot0f4();
    virtual void TESObjectREFRSlot0f5();
    virtual void TESObjectREFRSlot0f6();
    virtual void TESObjectREFRSlot0f7();
    virtual void TESObjectREFRSlot0f8();
    virtual void TESObjectREFRSlot0f9();
    virtual void TESObjectREFRSlot0fa();
    virtual void Reset3D();

    char pad08[0x10 - 0x08];
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInFileFlags;
    uint8_t cFormType;

    uint8_t GetFormType() const { return cFormType; }
};


struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESForm* pObjectReference;
    char pad28[8];
};

struct LOADED_REF_DATA {
    char pad00[0x20];
    uint8_t cFlags;

    bool GetFlag2() const { return (cFlags >> 1) & 1; }
};

class TESObjectREFR : public TESForm {
public:
    virtual NiAVObject* Get3D() const;
    void Set3DSimple(NiAVObject* ap3D, bool abQueue3DTasks);
    void UpdateReference3D();
    bool QUnderwater();
    void AddLight();
    bool TESObjectREFR_IsProceduralWater();
    bool IsLODWater() { return TESObjectREFR_IsProceduralWater(); }
    static bool RemoveMasterParticleAddonNodes(NiNode* apNode);
    static bool AddMasterParticleAddonNodes(NiNode* apNode, bool abOnlyIfRequested);

    bool HasLoadedFlag2() const { return pLoadedData ? pLoadedData->GetFlag2() : false; }
    TESForm* GetObjectReference() const { return data.pObjectReference; }
    bool IsUnderwaterFlagSet() const { return (iFormFlags >> 24) & 1; }

    char pad20[0xb8 - 0x20];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
};

class TESObjectLIGH : public TESForm {
public:
    void FixGravity(const NiPoint3& arAngle);
};

class Actor : public TESObjectREFR {
public:
    void ClearCached3DData();
};

class ProcessLists {
public:
    void NotifyActorLoaded(Actor* apActor) const;
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;



class TESObjectCELL : public TESForm {
public:
    NiNode* Load3D();
    void AttachReference3D(TESObjectREFR* apRef, bool abFadeIn, bool abQueueCellSort);

    char pad20[0x44 - 0x20];
    uint8_t cCellState;
};

class QueuedReference {
public:
    virtual void QueuedReferenceSlot000();
    virtual void QueuedReferenceSlot001();
    virtual void QueuedReferenceSlot002();
    virtual void QueuedReferenceSlot003();
    virtual void QueuedReferenceSlot004();
    virtual void QueuedReferenceSlot005();
    virtual void QueuedReferenceSlot006();
    virtual void QueuedReferenceSlot007();
    virtual void QueuedReferenceSlot008();
    virtual void QueuedReferenceSlot009();
    virtual void QueuedReferenceSlot00a();
    virtual void QueuedReferenceSlot00b();
    virtual void QueuedReferenceSlot00c();
    virtual void QueuedReferenceSlot00d();
    virtual void QueuedReferenceSlot00e();
    virtual void QueuedReferenceSlot00f();
    virtual void QueuedReferenceSlot010();
    virtual void QueuedReferenceSlot011();
    virtual void QueuedReferenceSlot012();
    virtual void QueuedReferenceSlot013();
    virtual void QueuedReferenceSlot014();
    virtual void QueuedReferenceSlot015();
    virtual void QueuedReferenceSlot016();
    virtual void QueuedReferenceSlot017();
    virtual void QueuedReferenceSlot018();
    virtual void QueuedReferenceSlot019();
    virtual void FinishAttach();

    char pad08[0x310 - 0x08];
    NiAVObject* spCloned3D;
};

class TES {
public:
    void AttachModel(TESObjectREFR* apRef, TESObjectCELL* apCell, QueuedReference* apQueuedReference, bool abMoved, NiAVObject* ap3D);
    void CleanTemp3D(TESObjectREFR* apRef);
    bool CanAttach3D(TESObjectREFR* apRef);
    void TES_PreCloneMove(TESObjectREFR* apRef);
    void PreCloneMove(TESObjectREFR* apRef) { TES_PreCloneMove(apRef); }
};

void TES::AttachModel(TESObjectREFR* apRef, TESObjectCELL* apCell, QueuedReference* apQueuedReference, bool abMoved, NiAVObject* ap3D)
{
    if (!apRef)
        return;
    CleanTemp3D(apRef);
    uint8_t eBaseType = apRef->GetObjectReference()->GetFormType();
    if (CanAttach3D(apRef)) {
        if (!abMoved)
            PreCloneMove(apRef);
        NiAVObject* p3D;
        if (apQueuedReference && (p3D = apQueuedReference->spCloned3D) != 0) {
            if (!apRef->TESObjectREFR::Get3D())
                apRef->Set3DSimple(p3D, false);
        } else {
            p3D = ap3D;
            if (!p3D)
                p3D = apRef->Load3D(false);
        }
        if (apQueuedReference)
            apQueuedReference->FinishAttach();
        if (p3D) {
            if (eBaseType == 0x2e) {
                if (p3D->m_pkParent)
                    p3D->m_pkParent->DetachChild(p3D);
            } else {
                apCell->Load3D();
                if (!apRef->IsLODWater()) {
                    apRef->UpdateReference3D();
                    apCell->AttachReference3D(apRef, false, true);
                }
                if (apRef->IsUnderwaterFlagSet() && apRef->QUnderwater())
                    TESObjectREFR::RemoveMasterParticleAddonNodes((NiNode*)p3D);
                else if (apRef->HasLoadedFlag2() && apCell && apCell->cCellState == 8)
                    TESObjectREFR::AddMasterParticleAddonNodes((NiNode*)p3D, false);
                apRef->AddLight();
                if (eBaseType == 0x22)
                    ((TESObjectLIGH*)apRef->GetObjectReference())->FixGravity(apRef->data.Angle);
            }
        }
        Actor* pActor = apRef->GetFormType() == 0x41 ? (Actor*)apRef : 0;
        if (pActor) {
            pActor->Reset3D();
            pActor->ClearCached3DData();
            BSTSingletonSDMBase_pinstanceS_ProcessLists->NotifyActorLoaded(pActor);
        }
    } else if (apQueuedReference && apQueuedReference->spCloned3D) {
        if (!abMoved)
            PreCloneMove(apRef);
        if (!apRef->TESObjectREFR::Get3D())
            apRef->Set3DSimple(apQueuedReference->spCloned3D, false);
    }
}
}   // namespace ns_TES_AttachModel

// @f4 0x1400face0  shared/fileio/TES.cpp:2199
namespace ns_TES_CleanTemp3D {
class TES;
struct NiAVObject_X;
class TESObjectREFR;

struct NiNode {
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
    virtual void v60();
    virtual void Notify(NiNode* n);
};

struct Loaded3D {
    char pad[0x28];
    NiNode* node;
};

class TESObjectREFR {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();
    virtual void d64();
    virtual void d65();
    virtual void d66();
    virtual void d67();
    virtual void d68();
    virtual void d69();
    virtual void d70();
    virtual void d71();
    virtual void d72();
    virtual void d73();
    virtual void d74();
    virtual void d75();
    virtual void d76();
    virtual void d77();
    virtual void d78();
    virtual void d79();
    virtual void d80();
    virtual void d81();
    virtual void d82();
    virtual void d83();
    virtual void d84();
    virtual void d85();
    virtual void d86();
    virtual void d87();
    virtual void d88();
    virtual void d89();
    virtual void d90();
    virtual void d91();
    virtual void d92();
    virtual void d93();
    virtual void d94();
    virtual void d95();
    virtual void d96();
    virtual void d97();
    virtual void d98();
    virtual void d99();
    virtual void d100();
    virtual void d101();
    virtual void d102();
    virtual void d103();
    virtual void d104();
    virtual void d105();
    virtual void d106();
    virtual void d107();
    virtual void d108();
    virtual void d109();
    virtual void d110();
    virtual void d111();
    virtual void d112();
    virtual void d113();
    virtual void d114();
    virtual void d115();
    virtual void d116();
    virtual void d117();
    virtual void d118();
    virtual void d119();
    virtual void d120();
    virtual void d121();
    virtual void d122();
    virtual void d123();
    virtual void d124();
    virtual void d125();
    virtual void d126();
    virtual void d127();
    virtual void d128();
    virtual void d129();
    virtual void d130();
    virtual void d131();
    virtual void d132();
    virtual void d133();
    virtual void d134();
    virtual void d135();
    virtual void d136();
    virtual void d137();
    virtual void d138();
    virtual void d139();
    virtual Loaded3D* GetLoadedData();
    bool HasTemp3D();
};

bool TESObjectREFR_GetVisibleDistant(TESObjectREFR* ref);
void TESObjectREFR_Set3DSimple(TESObjectREFR* ref, int a, bool b);
void TESObjectREFR_SetHasTemp3D(TESObjectREFR* ref, int a);

void TES_CleanTemp3D(TES* self, TESObjectREFR* apRef)
{
    if (TESObjectREFR_GetVisibleDistant(apRef) && apRef->GetLoadedData() && apRef->HasTemp3D()) {
        Loaded3D* data = apRef->GetLoadedData();
        NiNode* node = data->node;
        if (node) {
            node->Notify((NiNode*)apRef->GetLoadedData());
        }
        TESObjectREFR_Set3DSimple(apRef, 0, true);
        TESObjectREFR_SetHasTemp3D(apRef, 0);
    }
}
}   // namespace ns_TES_CleanTemp3D

// @f4 0x1400fad80  shared/fileio/TES.cpp:2175
namespace ns_TES_UpdateGridLights {
// src: PC_PDB_2019 0x1400fad80

class GridDistantArray;
class NiDirectionalLight;
class TESWorldSpace;




class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

class TES
{
public:
    void UpdateGridLights();

    uint64_t unk000;                              // +0x000
    uint64_t unk008;                              // +0x008
    GridDistantArray* pGridDistantA;              // +0x010
    GridCellArray* pGridCellA;                    // +0x018
    NiNode* pObjRoot;                             // +0x020
    NiNode* pLODLandRoot;                         // +0x028
    NiNode* pObjLODWaterRoot;                     // +0x030
    NiDirectionalLight* pObjLight;                // +0x038
    NiFogProperty* pObjFog;                       // +0x040
    int iCurrentGridX;                            // +0x048
    int iCurrentGridY;                            // +0x04C
    int iCurrentQueuedX;                          // +0x050
    int iCurrentQueuedY;                          // +0x054
    TESObjectCELL* pInteriorCell;                 // +0x058
    TESObjectCELL** pInteriorBuffer;              // +0x060
    TESObjectCELL** pExteriorBuffer;              // +0x068
    unsigned int iTempInteriorBufferSize;         // +0x070
    unsigned int iTempExteriorBufferSize;         // +0x074
    int iSaveGridX;                               // +0x078
    int iSaveGridY;                               // +0x07C
    void (*pfnTACCallbackFunc)();                 // +0x080
    void* pTACCallbackData;                       // +0x088
    TESRegion* pTACRegionFilter;                  // +0x090
    Sky* pSky;                                    // +0x098
    BSSimpleList<ImageSpaceModifierInstance*> listActiveImageSpaceModifiers;   // +0x0A0
    unsigned int iTotalToLoad;                    // +0x0B0
    unsigned int iLoaded;                         // +0x0B4
    unsigned __int64 CellCaptureStartTime;        // +0x0B8
    bool bDisablePercentageUpdate;                // +0x0C0
    bool bShowLANDborders;                        // +0x0C1
    bool bFadeWhenLoading;                        // +0x0C2
    bool bForceUpdateMultiBoundExterior;          // +0x0C3
    bool bCollisionBoxes;                         // +0x0C4
    bool bRunningCellTests;                       // +0x0C5
    bool bRunningCellTests2;                      // +0x0C6
    bool bRunningGraphicsTests;                   // +0x0C7
    bool bRunningCellListGraphicsTests;           // +0x0C8
    bool bRunningSubmergedObjectTest;             // +0x0C9
    bool bAllowUnusedPurge;                       // +0x0CA
    float fCell_delta_x;                          // +0x0CC
    float fCell_delta_y;                          // +0x0D0
    TESWorldSpace* pWorldSpace;                   // +0x0D8
};

extern SettingT<INIPrefSettingCollection> uGridsToLoad;

void TES::UpdateGridLights()
{
    for (unsigned int x = 0; x < uGridsToLoad.uValue.u; ++x)
    {
        for (unsigned int y = 0; y < uGridsToLoad.uValue.u; ++y)
        {
            TESObjectCELL* pCell = pGridCellA->Get(x, y)->pCell;
            if (pCell && pCell->cCellState == 8)
                pCell->AttachLights(true);
        }
    }

    if (pWorldSpace)
    {
        TESObjectCELL* pSkyCell = pWorldSpace->GetSkyCell();
        if (pSkyCell && pSkyCell->cCellState == 8)
            pSkyCell->AttachLights(true);
    }
}
}   // namespace ns_TES_UpdateGridLights

// @f4 0x1400fae30  shared/fileio/TES.cpp:10160
namespace ns_TES_GetWaterHeight {


// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& arPos) const;
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;

    char pad000[0x1a8];
    float fLODWaterHeight;  // 0x1a8 src: reasoned name (the world's water height when no cell is loaded there)
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    float GetWaterHeight(const NiPoint3& arPos);

    char pad00[0x58];
    TESObjectCELL* pInteriorCell;  // 0x58
    char pad60[0x78];
    TESWorldSpace* pWorldSpace;    // 0xd8
};

// src: PC_PDB_2019 0x1400fae30
float TES::GetWaterHeight(const NiPoint3& arPos)
{
    float fheight;
    float fexteriorHeight = -FLT_MAX;
    if (pWorldSpace)
    {
        if (pInteriorCell)
        {
            pInteriorCell->GetWaterHeight(arPos, fheight, 0);
            return fheight;
        }
        TESObjectCELL* pCell = pWorldSpace->GetCellFromWorldCoord(arPos);
        if (pCell)
        {
            fexteriorHeight = pCell->GetExteriorWaterHeight();
            short sX;
            short sY;
            {
                int x;
                int y;
                pCell->GetDataXandY(x, y);
                sX = (short)x;
                sY = (short)y;
            }
            // look for water in the 3x3 block of cells around this one
            float fwaterHeight = 0.0f;
            for (short i = sX - 1; i < sX + 2; ++i)
            {
                for (short j = sY - 1; j < sY + 2; ++j)
                {
                    TESObjectCELL* pNeighbor = pWorldSpace->GetCellFromKey((i << 16) | (unsigned short)j);
                    if (pNeighbor && pNeighbor != pCell && pNeighbor->GetWaterHeight(arPos, fwaterHeight, 0))
                        return fwaterHeight;
                }
            }
        }
        else
        {
            return pWorldSpace->fLODWaterHeight;
        }
    }
    return fexteriorHeight;
}
}   // namespace ns_TES_GetWaterHeight
