// src/f4staging/f4blk_140490000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140493020
namespace f4m_140493020 {
// src: PC_PDB_2019 0x140493020
// Returns this world's climate, or walks parent worldspaces that inherit climate.

class TESClimate;

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	TESClimate* GetClimate() const;

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const;

private:
	uint8_t _pad0[0x80];
	TESClimate* pClimate;
	unsigned char cFlags;
	uint8_t _pad1;
	unsigned short sParentUseFlags;
	uint8_t _pad2[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags) const
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

TESClimate* TESWorldSpace::GetClimate() const
{
	if (GetParentWorld(PU_CLIMATE)) {
		return GetParentWorld(PU_CLIMATE)->GetClimate();
	}
	return pClimate;
}
}   // namespace f4m_140493020

// @f4 0x140493060
namespace f4m_140493060 {
struct Obj {
    char m_pad_0x0[0x80];
    void* m_value;
};

void FUN_140493060(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_140493060

// @f4 0x140493160
namespace f4m_140493160 {
struct Flags
{
	char pad00[0x88];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool FUN_140493160(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140493160

// @f4 0x140493180
namespace f4m_140493180 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask2(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x2;
    } else {
        fields[136] &= ~0x2;
    }
}
}   // namespace f4m_140493180

// @f4 0x1404931a0
namespace f4m_1404931a0 {
// src: RTTI
class TESWorldSpace {
public:
    bool GetCantWaitHere();

    uint8_t pad00[0x10];
    uint32_t flags;
};

// Bit 19 of the flags at +0x10.  src: modding community (Buffout 4 PDB)
bool TESWorldSpace::GetCantWaitHere()
{
    return ((flags >> 19) & 1) ? true : false;
}
}   // namespace f4m_1404931a0

// @f4 0x1404931b0
namespace f4m_1404931b0 {
extern "C" void FUN_1404931b0(void* rcx, uint8_t r8)
{
    uint32_t* target = (uint32_t*)((uint8_t*)rcx + 0x10);

    if (r8 != 0)
    {
        *target |= 0x80000;
    }
    else
    {
        *target &= 0xfff7ffff;
    }
}
}   // namespace f4m_1404931b0

// @f4 0x1404931d0
namespace f4m_1404931d0 {
struct Object_1404931d0
{
    bool FUN_1404931d0() const;

    uint8_t unk00[0x8C];
    bool flag : 1; // 0x8C, bit 0
};

// Whether flag bit 0 is set.
bool Object_1404931d0::FUN_1404931d0() const
{
    return flag;
}
}   // namespace f4m_1404931d0

// @f4 0x1404931e0
namespace f4m_1404931e0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt8CMask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[140] |= 0x1;
    } else {
        fields[140] &= ~0x1;
    }
}
}   // namespace f4m_1404931e0

// @f4 0x140493200
namespace f4m_140493200 {
struct Flags
{
	char pad00[0x88];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool FUN_140493200(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140493200

// @f4 0x140493220
namespace f4m_140493220 {
void FUN_140493220(void* worldSpace, bool enabled)
{
    char* record = static_cast<char*>(worldSpace);
    uint8_t& flags = *reinterpret_cast<uint8_t*>(record + 0x88);
    if (enabled)
        flags |= 4;
    else
        flags &= ~4;
}
}   // namespace f4m_140493220

// @f4 0x140493240
namespace f4m_140493240 {
// src: PC_PDB_2019 0x140493240

// Types this unit uses that the shared headers do not declare yet (standards Q5 debt).
struct TESObjectCELL;
struct BGSTerrainManager;
struct TESClimate;
struct TESRegionDataList;
struct TESRegionPointList;
struct TESWeather;

// TESFullName and TESTexture: the base classes of TESWorldSpace between offsets 32 and 64.
// Their contents are not touched by this unit, so only their sizes are modelled.
struct TESFullName {
    void* unk00;
    void* unk08;
};

struct TESTexture {
    void* unk00;
    void* unk08;
};

// NiColor: an RGB triple.
struct NiColor {
    float red;
    float green;
    float blue;
};

// The form-state bits of TESForm::flags, read one at a time.
struct TESFormFlagBits {
    unsigned int bit0 : 5;
    unsigned int bit5 : 1;
    unsigned int bit6 : 1;
    unsigned int bit7 : 25;
};

// TESForm: the base of every plugin form.
class TESForm {
public:
    void* vtbl;
    void* pStatic;
    union {
        unsigned int flags;
        TESFormFlagBits flagBits;
    };
    unsigned char formFlags;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned int formID;
    unsigned int referenceID;
};

class TESWorldSpace;

// TESRegion: one climate/land region of a world space.  src: PC_PDB_2019 0x140493240
class TESRegion : public TESForm {
public:
    TESRegionDataList* pDataList;
    BSSimpleList<TESRegionPointList*>* pPointLists;
    TESWorldSpace* pWorldSpace;
    TESWeather* pCurrentWeather;
    NiColor EmittanceColor;
    float LODDistanceModifier;
    float OcclusionAccuracy;
};

// A node of the registry's border-region list. The list links through pData, so a node's pNext
// points at the pData member of the following node.
struct BorderRegionNode {
    void* unk00;
    TESRegion* pData;
    BorderRegionNode* pNext;
};

// TESDataHandler: the plugin form registry singleton. Only the head of the border-region list is
// modelled here; it sits at offset 0xF50 in the original layout.
struct TESDataHandlerLayout {
    char data[0xF50];
};

class TESDataHandler {
public:
    TESDataHandlerLayout unk000;
    BorderRegionNode* pBorderRegionList;
};

extern TESDataHandler* DAT_1458cf080;

// TESWorldSpace: a world, its cells and its climate.  src: PC_PDB_2019 0x140493240
class TESWorldSpace : public TESForm {
public:
    TESFullName fullName;
    TESTexture texture;
    // CellMap (BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable>, 48 bytes): internals not modelled.
    void* CellMap_a;
    void* CellMap_b;
    void* CellMap_c;
    void* CellMap_d;
    void* CellMap_e;
    void* CellMap_f;
    TESObjectCELL* pPersistentCell;
    BGSTerrainManager* pTerrainManager;
    TESClimate* pClimate;
    unsigned char cFlags;

    TESRegion* GetBorderRegion(bool abForceCheck) const;
};

TESRegion* TESWorldSpace::GetBorderRegion(bool abForceCheck) const {
    TESRegion* pRegion = NULL;
    if (((cFlags & 4) != 0) || abForceCheck) {
        BorderRegionNode* pNode = DAT_1458cf080->pBorderRegionList;
        while (pNode != NULL) {
            TESRegion* pCandidate = pNode->pData;
            if (pCandidate == NULL) {
                break;
            }
            pNode = (pNode->pNext != NULL) ? reinterpret_cast<BorderRegionNode*>(reinterpret_cast<char*>(pNode->pNext) - offsetof(BorderRegionNode, pData)) : NULL;
            const unsigned int& uiFlags = pCandidate->flags;
            pRegion = (static_cast<unsigned char>((uiFlags >> 6) & 1) != 0 && static_cast<unsigned char>((uiFlags >> 5) & 1) == 0 && pCandidate->pWorldSpace == this) ? pCandidate : pRegion;
            if (pRegion == NULL) {
                continue;
            }
            break;
        }
    }
    return pRegion;
}
}   // namespace f4m_140493240

// @f4 0x1404932b0
namespace f4m_1404932b0 {
struct Flags
{
	char pad00[0x88];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool FUN_1404932b0(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1404932b0

// @f4 0x1404932d0
namespace f4m_1404932d0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask8(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x8;
    } else {
        fields[136] &= ~0x8;
    }
}
}   // namespace f4m_1404932d0

// @f4 0x1404932f0
namespace f4m_1404932f0 {
// An object with packed flags at +0x88.  src: reasoned name
struct Flags {
    char unknown000[0x88];
    uint8_t bits;

    uint32_t FUN_1404932f0() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::FUN_1404932f0() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_1404932f0

// @f4 0x140493310
namespace f4m_140493310 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask10(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x10;
    } else {
        fields[136] &= ~0x10;
    }
}
}   // namespace f4m_140493310

// @f4 0x140493330
namespace f4m_140493330 {
// An object with packed flags at +0x88.  src: reasoned name
struct Flags {
    char unknown000[0x88];
    uint8_t bits;

    uint32_t FUN_140493330() const;
};

// The 1-bit field at bit 5.
uint32_t Flags::FUN_140493330() const
{
    return (bits >> 5) & 1;
}
}   // namespace f4m_140493330

// @f4 0x140493350
namespace f4m_140493350 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask20(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x20;
    } else {
        fields[136] &= ~0x20;
    }
}
}   // namespace f4m_140493350

// @f4 0x140493370
namespace f4m_140493370 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightByteAt88By7(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[136]) >> 0x7;
}
}   // namespace f4m_140493370

// @f4 0x140493390
namespace f4m_140493390 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt88Mask80(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[136] |= 0x80;
    } else {
        fields[136] &= ~0x80;
    }
}
}   // namespace f4m_140493390

// @f4 0x1404933b0
namespace f4m_1404933b0 {
// src: PC_PDB_2019 0x1404933b0

class TESWorldSpace
{
    enum PARENT_USE_FLAG
    {
        PU_LAND,
        PU_LOD,
        PU_MAP,
        PU_WATER,
        PU_CLIMATE,
        PU_UNUSED,
        PU_SKYCELL,
        PU_COUNT
    };

    char pad0[0x8a];
    unsigned short sParentUseFlags;
    char pad8c[0x188 - 0x8c];
    TESWorldSpace* pParentWorld;
    char pad190[0x218 - 0x190];
    float fDefaultLandHeight;
    float fDefaultWaterHeight;

    bool GetParentUseFlag(PARENT_USE_FLAG aeFlag) const
    {
        if (static_cast<unsigned int>(aeFlag) < PU_COUNT)
            return (sParentUseFlags & (1 << aeFlag)) != 0;
        return true;
    }

    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const
    {
        if (pParentWorld)
        {
            if (!GetParentUseFlag(aeFlags))
                return nullptr;
        }
        return pParentWorld;
    }

public:
    float GetDefaultLandHeight();
};

float TESWorldSpace::GetDefaultLandHeight()
{
    if (GetParentWorld(PU_LAND))
        return GetParentWorld(PU_LAND)->GetDefaultLandHeight();
    return fDefaultLandHeight;
}
}   // namespace f4m_1404933b0

// @f4 0x1404933f0
namespace f4m_1404933f0 {
void FUN_1404933f0(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x218) = value;
}
}   // namespace f4m_1404933f0

// @f4 0x140493400
namespace f4m_140493400 {
// src: PC_PDB_2019 0x140493400

class TESWorldSpace
{
    enum PARENT_USE_FLAG
    {
        PU_LAND,
        PU_LOD,
        PU_MAP,
        PU_WATER,
        PU_CLIMATE,
        PU_UNUSED,
        PU_SKYCELL,
        PU_COUNT
    };

    char pad0[0x8a];
    unsigned short sParentUseFlags;
    char pad8c[0x188 - 0x8c];
    TESWorldSpace* pParentWorld;
    char pad190[0x218 - 0x190];
    float fDefaultLandHeight;
    float fDefaultWaterHeight;

    bool GetParentUseFlag(PARENT_USE_FLAG aeFlag) const
    {
        if (static_cast<unsigned int>(aeFlag) < PU_COUNT)
            return (sParentUseFlags & (1 << aeFlag)) != 0;
        return true;
    }

    TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const
    {
        if (pParentWorld)
        {
            if (!GetParentUseFlag(aeFlags))
                return nullptr;
        }
        return pParentWorld;
    }

public:
    float GetDefaultWaterHeight();
};

float TESWorldSpace::GetDefaultWaterHeight()
{
    if (GetParentWorld(PU_LAND))
        return GetParentWorld(PU_LAND)->GetDefaultWaterHeight();
    return fDefaultWaterHeight;
}
}   // namespace f4m_140493400

// @f4 0x140493440
namespace f4m_140493440 {
void FUN_140493440(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x21c) = value;
}
}   // namespace f4m_140493440

// @f4 0x140493450
namespace f4m_140493450 {
extern void *FUN_140493890(void *object);
extern void *FUN_14037f080(void *source, bool create);
// src: reasoned — uses cached data or requests a creatable fallback from the
// object.
void *ResolveCachedOrCreatedData(void *object) {
  void *cached =
      *reinterpret_cast<void **>(static_cast<uint8_t *>(object) + 0x228);
  if (!cached) {
    void *source = FUN_140493890(object);
    if (source)
      return FUN_14037f080(source, true);
  }
  return cached;
}
}   // namespace f4m_140493450

// @f4 0x140493490
namespace f4m_140493490 {
extern "C" void FUN_1400244d0(BSSpinLock* self, uint32_t a);
extern "C" void* FUN_140493df0(void* self, void* a);
extern "C" bool FUN_1403b4d90(void* self, void* a, void* b, uint32_t c);
extern "C" BSSpinLock DAT_1459d97d8;
extern "C" volatile long DAT_1459d97dc;

extern "C" bool FUN_140493490(void* self, void* a, void* b)
{
    FUN_1400244d0(&DAT_1459d97d8, 0);
    bool result = false;
    void* found = FUN_140493df0(self, a);
    if (found != nullptr) {
        result = FUN_1403b4d90(found, a, b, 0);
    }
    long val = DAT_1459d97dc;
    long next = val - 1;
    if (next == 0) {
        DAT_1459d97d8.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1459d97dc, 0, val);
    } else {
        _InterlockedDecrement(&DAT_1459d97dc);
    }
    return result;
}
}   // namespace f4m_140493490

// @f4 0x1404935a0
namespace f4m_1404935a0 {
struct Object
{
    uint8_t unknown000[0x8a];
    uint8_t unknown08a;
    uint8_t unknown08b[0xfd];
    void* unknown188;
};

void* FUN_1404935a0(Object* object, uint32_t index)
{
    void* result = object->unknown188;
    if (result != nullptr && index <= 6) {
        uint8_t mask = 1 << index;
        if ((object->unknown08a & mask) == 0)
            return nullptr;
    }
    return result;
}
}   // namespace f4m_1404935a0

// @f4 0x1404935e0
namespace f4m_1404935e0 {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* FUN_1404935e0(Obj* self) { return self->m_value; }
}   // namespace f4m_1404935e0

// @f4 0x1404935f0
namespace f4m_1404935f0 {
struct TargetStruct
{
    uint8_t unk00[0x8a];
    uint16_t unk8a;
    uint8_t unk8c[0x188 - 0x8c];
    void* unk188;
};

extern "C" void FUN_1404935f0(TargetStruct* self, void* value)
{
    self->unk188 = value;

    if (value == nullptr)
    {
        self->unk8a = 0;
    }
}
}   // namespace f4m_1404935f0

// @f4 0x140493610
namespace f4m_140493610 {
// src: PC_PDB_2019 0x140493610
// Returns this world's map data, or walks parent worldspaces that inherit map data.

struct WORLD_MAP_DATA {
	uint8_t _opaque[16];
};

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	WORLD_MAP_DATA* GetWorldMapData();

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags);

private:
	uint8_t _pad0[0x8a];
	unsigned short sParentUseFlags;
	uint8_t _pad1[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
	uint8_t _pad2[0x1ac - 0x190];
	WORLD_MAP_DATA WorldMapData;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags)
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

WORLD_MAP_DATA* TESWorldSpace::GetWorldMapData()
{
	if (GetParentWorld(PU_MAP)) {
		return GetParentWorld(PU_MAP)->GetWorldMapData();
	}
	return &WorldMapData;
}
}   // namespace f4m_140493610

// @f4 0x140493690
namespace f4m_140493690 {
// src: PC_PDB_2019 0x140493690
// Returns the world-map texture name, using the parent when map data is inherited.

// Q5: private types the shared headers lack.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	const char* GetWorldMapTextureName();

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags);

private:
	uint8_t _pad0[0x38];
	BSFixedString mapTextureName;
	uint8_t _pad1[0x8a - 0x40];
	unsigned short sParentUseFlags;
	uint8_t _pad2[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags)
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

const char* TESWorldSpace::GetWorldMapTextureName()
{
	if (GetParentWorld(PU_MAP)) {
		return GetParentWorld(PU_MAP)->mapTextureName.QString();
	}
	return mapTextureName.QString();
}
}   // namespace f4m_140493690

// @f4 0x140493890
namespace f4m_140493890 {
class TESFile;
class BGSLocation;

class TESForm {
public:
    uint8_t pad00[0x10];
    uint32_t uiFormFlags;
    uint8_t pad14[0x0C];

    bool GetInitialized() const {
        return (uiFormFlags & 8) != 0;
    }

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSEncounterZone : public TESForm {
public:
    uint8_t pad20[0x08];
    BGSLocation* pLocation;
};

extern BGSEncounterZone* DAT_1459d6470;

class TESWorldSpace : public TESForm {
public:
    uint8_t pad20[0x208];
    BGSEncounterZone* pEncounterZone;
    BGSLocation* pLocation;

    BGSLocation* GetLocation() const;
};

// src: PC_PDB_2019 0x140493890
BGSLocation* TESWorldSpace::GetLocation() const {
    BGSLocation* pLoc = pLocation;
    if (!pLoc && pEncounterZone) {
        BGSEncounterZone* pZone = pEncounterZone;
        if (!GetInitialized()) {
            unsigned int uitempint = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pZone));
            TESForm::AddCompileIndex(uitempint, const_cast<TESWorldSpace*>(this)->GetFile(-1));
            pZone = static_cast<BGSEncounterZone*>(TESForm::GetFormByNumericID(uitempint));
        }
        if (pZone && pZone != DAT_1459d6470) {
            return pZone->pLocation;
        }
    }
    return pLoc;
}
}   // namespace f4m_140493890

// @f4 0x140493910
namespace f4m_140493910 {
// src: PC_PDB_2019 0x140493910
// Returns this world's water type, walking parents that inherit water, else a default.

class TESWaterForm;

extern TESWaterForm* g_1459d9690;

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	TESWaterForm* GetWaterType() const;

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const;

private:
	uint8_t _pad0[0x8a];
	unsigned short sParentUseFlags;
	uint8_t _pad1[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
	uint8_t _pad2[0x198 - 0x190];
	TESWaterForm* pWorldWater;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags) const
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

TESWaterForm* TESWorldSpace::GetWaterType() const
{
	if (GetParentWorld(PU_WATER)) {
		return GetParentWorld(PU_WATER)->GetWaterType();
	}
	if (pWorldWater) {
		return pWorldWater;
	}
	return g_1459d9690;
}
}   // namespace f4m_140493910

// @f4 0x140493960
namespace f4m_140493960 {
struct Obj {
    char m_pad_0x0[0x198];
    void* m_value;
};

void FUN_140493960(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_140493960

// @f4 0x140493970
namespace f4m_140493970 {
// src: PC_PDB_2019 0x140493970
// Returns this world's LOD water type, walking parents that inherit LOD water, else a default.

class TESWaterForm;

extern TESWaterForm* g_1459d9690;

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESWorldSpace {
public:
	enum PARENT_USE_FLAG {
		PU_LAND = 0,
		PU_LOD = 1,
		PU_MAP = 2,
		PU_WATER = 3,
		PU_CLIMATE = 4,
		PU_IMAGESPACE = 5
	};

	TESWaterForm* GetLODWaterType() const;

	TESWorldSpace* GetParentWorld(PARENT_USE_FLAG aeFlags) const;

private:
	uint8_t _pad0[0x8a];
	unsigned short sParentUseFlags;
	uint8_t _pad1[0x188 - 0x8c];
	TESWorldSpace* pParentWorld;
	uint8_t _pad2[0x1a0 - 0x190];
	TESWaterForm* pLODWater;
};

inline TESWorldSpace* TESWorldSpace::GetParentWorld(PARENT_USE_FLAG aeFlags) const
{
	if (pParentWorld && !(sParentUseFlags & static_cast<unsigned short>(1 << aeFlags))) {
		return nullptr;
	}
	return pParentWorld;
}

TESWaterForm* TESWorldSpace::GetLODWaterType() const
{
	if (GetParentWorld(PU_LOD)) {
		return GetParentWorld(PU_LOD)->GetLODWaterType();
	}
	if (pLODWater) {
		return pLODWater;
	}
	return g_1459d9690;
}
}   // namespace f4m_140493970

// @f4 0x1404939c0
namespace f4m_1404939c0 {
struct Obj {
    char m_pad_0x0[0x1a0];
    void* m_value;
};

void FUN_1404939c0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1404939c0

// @f4 0x1404939d0
namespace f4m_1404939d0 {
struct Obj {
    char m_pad_0x0[0x1d0];
    void* m_value;
};

void* FUN_1404939d0(Obj* self) { return self->m_value; }
}   // namespace f4m_1404939d0

// @f4 0x1404939e0
namespace f4m_1404939e0 {
struct Obj {
    char m_pad_0x0[0x1d0];
    void* m_value;
};

void FUN_1404939e0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1404939e0

// @f4 0x140493d80
namespace f4m_140493d80 {
struct Point2
{
    float x;
    float y;
};

inline float Floor(float value)
{
    float result = static_cast<float>(static_cast<int>(value));
    return value - result >= 0.0f ? result : result - 1.0f;
}

// Packs the 4096-unit cell coordinates of a point into one key: x in the high half, y in the low half.
uint32_t FUN_140493d80(const Point2& point)
{
    int cellX = static_cast<int>(Floor(point.x)) >> 12;
    int cellY = static_cast<int>(Floor(point.y)) >> 12;
    return (cellX << 16) | static_cast<uint16_t>(cellY);
}
}   // namespace f4m_140493d80

// @f4 0x140493df0
namespace f4m_140493df0 {
extern "C" int FUN_140066950(void* a1, int a2);

// FUN_140493df0: packs a world X/Z position into a signed 16.16 grid cell key
// and hands it to the cell lookup; positions outside the key range are rejected.
int FUN_140493df0(void* a1, const float* pos)
{
    float x = pos[0];
    float tx = (float)(int)x;
    float fracX = x - tx;
    if (!(fracX >= 0.0f))
        tx -= 1.0f;
    int cellX = (int)tx >> 12;

    float z = pos[1];
    float tz = (float)(int)z;
    float fracZ = z - tz;
    if (!(fracZ >= 0.0f))
        tz -= 1.0f;
    int cellZ = (int)tz >> 12;

    if (cellX > 32767 || cellZ > 32767 || cellX < -32768 || cellZ < -32768)
        return 0;

    int packed = ((short)cellX << 16) | (unsigned short)cellZ;
    return FUN_140066950(a1, packed);
}
}   // namespace f4m_140493df0

// @f4 0x140493e80
namespace f4m_140493e80 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class TESForm
{
public:
    virtual ~TESForm();
    char cFormData[0x18];
};
class TESFullName
{
public:
    virtual ~TESFullName();
    const char* pName;
};
class TESTexture
{
public:
    virtual ~TESTexture();
    const char* pTexture;
};
class TESObjectCELL;

class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    TESObjectCELL* GetCellByIndex(unsigned int aiIndex) const;

    BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable> CellMap;
};

// src: PC_PDB_2019 0x140493e80
TESObjectCELL* TESWorldSpace::GetCellByIndex(unsigned int aiIndex) const
{
    TESObjectCELL* pCell = 0;
    for (BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable>::const_iterator it = CellMap.begin(), itEnd = CellMap.end(); it != itEnd && !pCell; ++it)
    {
        const BSTScatterTableEntry<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage>* pEntry = it.operator->();
        if (pEntry && pEntry->kValue)
        {
            if (aiIndex == 0)
                pCell = pEntry->kValue;
            else
                --aiIndex;
        }
    }
    return pCell;
}
}   // namespace f4m_140493e80

// @f4 0x140493f10
namespace f4m_140493f10 {
struct Obj {
    char m_pad_0x0[0x4c];
    int m_a;
    int m_b;
};
int FUN_140493f10(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140493f10
