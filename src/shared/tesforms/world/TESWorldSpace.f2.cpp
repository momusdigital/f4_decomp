// Functions of shared/tesforms/world/TESWorldSpace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "NiPoint2.h"
#include "types/TESObjectCELL.h"
#include "TESObjectREFR.h"

// @f4 0x140491780  shared/tesforms/world/TESWorldSpace.cpp:789
namespace ns_TESWorldSpace_LoadPartial {
// src: PC_PDB_2019 0x140491780

extern __declspec(thread) uint32_t etMemContextS;

struct TESFile;
struct TESWorldSpace;

struct OFFSET_DATA
{
    uint8_t pad[0x10];
    uint64_t minCoords;
    uint64_t maxCoords;
};

struct ShortPoint
{
    float x;
    float y;
};

struct TESWorldSpace
{
    uint8_t pad[0x1d8];
    float minX;
    float minY;
    float maxX;
    float maxY;
    uint8_t rest[0x250];

    bool LoadPartial(TESFile* apFile);
};

extern "C" int TESFile_GetTESChunk(TESFile* file);
extern "C" bool TESFile_NextChunk(TESFile* file);
extern "C" bool TESFile_GetChunkData_uint(TESFile* file, void* data, unsigned int size);
extern "C" bool TESFile_GetMaster(const unsigned int* flags);
extern "C" OFFSET_DATA* TESWorldSpace_CreateOffsetData(TESWorldSpace* self, TESFile* file);


inline float Lower2(float a, float b) { return (b >= a) ? b : a; }

inline float Upper2(float a, float b) { return (b <= a) ? b : a; }

struct MemoryContext
{
    uint32_t saved;
    MemoryContext() : saved(etMemContextS) { etMemContextS = 0x68; }
    ~MemoryContext() { etMemContextS = saved; }
};

bool TESWorldSpace::LoadPartial(TESFile* apFile)
{
    MemoryContext context;

    int chunk = TESFile_GetTESChunk(apFile);
    if (!chunk)
        return true;

    for (;;)
    {
        switch (chunk)
        {
        case 0x394d414e:
            ShortPoint highPoint;
            TESFile_GetChunkData_uint(apFile, &highPoint, 8);
            maxX = (maxX > highPoint.x) ? maxX : highPoint.x;
            maxY = (maxY > highPoint.y) ? maxY : highPoint.y;
            if (TESFile_GetMaster((const unsigned int*)apFile))
            {
                OFFSET_DATA* data = TESWorldSpace_CreateOffsetData(this, apFile);
                data->maxCoords = *(uint64_t*)&highPoint;
            }
            break;
        case 0x304d414e:
            ShortPoint lowPoint;
            TESFile_GetChunkData_uint(apFile, &lowPoint, 8);
            minX = (minX < lowPoint.x) ? minX : lowPoint.x;
            minY = (minY < lowPoint.y) ? minY : lowPoint.y;
            if (TESFile_GetMaster((const unsigned int*)apFile))
            {
                OFFSET_DATA* data = TESWorldSpace_CreateOffsetData(this, apFile);
                data->minCoords = *(uint64_t*)&lowPoint;
            }
            break;
        }

        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
        if (!chunk)
            break;
    }

    return true;
}
}   // namespace ns_TESWorldSpace_LoadPartial

// @f4 0x140492e90  shared/tesforms/world/TESWorldSpace.cpp:4851
namespace ns_TESWorldSpace_GetMinimumCellCoord {
extern float real_3f800000;

struct TESWorldSpace
{
    uint8_t unk000[0x1d8];
    float MinimumCoords_x;
    float MinimumCoords_y;
    void GetMinimumCellCoord(int32_t* outX, int32_t* outY) const;
};

void TESWorldSpace::GetMinimumCellCoord(int32_t* arOutCellX, int32_t* arOutCellY) const
{
    float value = MinimumCoords_x;
    float one = real_3f800000;
    float zero = 0.0f;
    float whole = (float)(int32_t)value;
    float fraction = value - whole;
    if (fraction < zero)
        whole -= one;
    *arOutCellX = (int32_t)whole >> 12;

    value = MinimumCoords_y;
    whole = (float)(int32_t)value;
    fraction = value - whole;
    if (fraction < zero)
        whole -= one;
    *arOutCellY = (int32_t)whole >> 12;
}
}   // namespace ns_TESWorldSpace_GetMinimumCellCoord

// @f4 0x140492f00  shared/tesforms/world/TESWorldSpace.cpp:4860
namespace ns_TESWorldSpace_GetMaximumCellCoord {
extern float real_3f800000;

struct TESWorldSpace
{
    uint8_t unk000[0x1e0];
    float MaximumCoords_x;
    float MaximumCoords_y;
    void GetMaximumCellCoord(int32_t* outX, int32_t* outY);
};

void TESWorldSpace::GetMaximumCellCoord(int32_t* arOutCellX, int32_t* arOutCellY)
{
    float value = MaximumCoords_x;
    float one = real_3f800000;
    int32_t truncated = (int32_t)value;
    float fraction = value - (float)truncated;
    float whole = (float)truncated;
    if (fraction < 0.0f)
        whole = whole - one;
    *arOutCellX = (int32_t)whole >> 12;

    value = MaximumCoords_y;
    truncated = (int32_t)value;
    fraction = value - (float)truncated;
    whole = (float)truncated;
    if (fraction < 0.0f)
        whole = whole - one;
    *arOutCellY = (int32_t)whole >> 12;
}
}   // namespace ns_TESWorldSpace_GetMaximumCellCoord

// @f4 0x140493650  shared/tesforms/world/TESWorldSpace.cpp:2638
extern "C" float real_bf800000;

struct TESWorldSpace_GetHideMapMarkers_Struct {
    uint8_t unk000[0x1bc];
    float unk1bc;
    float unk1c0;
    float unk1c4;
    float unk1c8;
};

extern "C" bool TESWorldSpace_GetHideMapMarkers(TESWorldSpace_GetHideMapMarkers_Struct* self)
{
    if (self->unk1c0 != 0.0f)
        goto fail;
    if (self->unk1c4 != 0.0f)
        goto fail;
    if (self->unk1c8 != 0.0f)
        goto fail;
    if (self->unk1bc != real_bf800000)
        goto fail;
    return true;
fail:
    return false;
}

// @f4 0x1404936d0  shared/tesforms/world/TESWorldSpace.cpp:4256
namespace ns_TESWorldSpace_AdjustMapMarkerCoord {
// src: PC_PDB_2019 0x1404936d0
// Applies world-map offset and scale to a map marker coordinate.


struct WORLD_MAP_OFFSET_DATA {
	float fMapScale;
	float fOffsetX;
	float fOffsetY;
	float fOffsetZ;
};

extern const float real_3f800000;
extern const float real_3f000000;

class TESWorldSpace {
public:
	void AdjustMapMarkerCoord(NiPoint3& aMapCoord, bool abInverse);

private:
	uint8_t _pad0[0x1bc];
	WORLD_MAP_OFFSET_DATA WorldMapOffsetData;
	uint8_t _pad1[0x1d8 - 0x1cc];
	NiPoint2 MinimumCoords;
	NiPoint2 MaximumCoords;
};

void TESWorldSpace::AdjustMapMarkerCoord(NiPoint3& aMapCoord, bool abInverse)
{
	if (abInverse) {
		aMapCoord.x -= WorldMapOffsetData.fOffsetX;
		aMapCoord.y -= WorldMapOffsetData.fOffsetY;
		aMapCoord.z -= WorldMapOffsetData.fOffsetZ;
	}

	float fScale = WorldMapOffsetData.fMapScale;
	if (fScale != real_3f800000 && fScale != 0.0f) {
		NiPoint3 kCenter;
		kCenter.x = MinimumCoords.x + MaximumCoords.x;
		kCenter.y = MinimumCoords.y + MaximumCoords.y;
		kCenter.z = 0.0f;
		kCenter.x *= real_3f000000;
		kCenter.y *= real_3f000000;

		NiPoint3 kDelta;
		kDelta.x = aMapCoord.x - kCenter.x;
		kDelta.y = aMapCoord.y - kCenter.y;
		kDelta.z = aMapCoord.z - kCenter.z;

		float fFactor = abInverse ? (real_3f800000 / fScale) : fScale;
		kDelta.x *= fFactor;
		kDelta.y *= fFactor;
		kDelta.z *= fFactor;

		aMapCoord.x = kCenter.x + kDelta.x;
		aMapCoord.y = kCenter.y + kDelta.y;
		aMapCoord.z = kCenter.z + kDelta.z;
	}

	if (!abInverse) {
		aMapCoord.x += WorldMapOffsetData.fOffsetX;
		aMapCoord.y += WorldMapOffsetData.fOffsetY;
		aMapCoord.z += WorldMapOffsetData.fOffsetZ;
	}
}
}   // namespace ns_TESWorldSpace_AdjustMapMarkerCoord

// @f4 0x140497320  shared/tesforms/world/TESWorldSpace.cpp:4738
namespace ns_TESWorldSpace_GetMaxHeightAtPoint {

extern const float HALF_CELL_WIDTH_FLOAT;
extern int TESWorldSpace_iMinLowResMaxHeight;

static inline short GetCellCoord(float afCoord) {
    float fwhole = float(int(afCoord));
    return short(int(afCoord - fwhole >= 0 ? fwhole : fwhole - 1.0f) >> 12);
}

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
    bool GetMaxHeightAtPoint(const NiPoint3& aPoint, float& afOutMaxHeight) const;

    char pad[0x2c8];
    unsigned char* pMaxHeightData;
};

// src: PC_PDB_2019 0x140497320
bool TESWorldSpace::GetMaxHeightAtPoint(const NiPoint3& aPoint, float& afOutMaxHeight) const {
    short x = GetCellCoord(aPoint.x);
    short y = GetCellCoord(aPoint.y);
    TESObjectCELL* pcell = GetCellFromKey((unsigned(x) << 16) | static_cast<unsigned short>(y));
    if (pcell && pcell->GetMaxHeightAtPoint(aPoint, afOutMaxHeight))
        return true;
    const short* pheader = reinterpret_cast<const short*>(pMaxHeightData);
    const unsigned int* pdata = pMaxHeightData ? reinterpret_cast<const unsigned int*>(pMaxHeightData + 8) : 0;
    if (!pheader || !pdata)
        return false;
    if (x >= pheader[0] && x <= pheader[2] && y >= pheader[1] && y <= pheader[3]) {
        unsigned int uilowresdata = pdata[(x - pheader[0]) * (pheader[3] - pheader[1] + 1) + y - pheader[1]];
        float fscale = 1.0f / HALF_CELL_WIDTH_FLOAT;
        int iy = int(fmodf(fabsf(aPoint.y), 4096.0f) * fscale);
        int ix = int(fmodf(fabsf(aPoint.x), 4096.0f) * fscale);
        afOutMaxHeight = float((reinterpret_cast<const char*>(&uilowresdata)[iy * 2 + ix] << 8) + TESWorldSpace_iMinLowResMaxHeight);
    }
    return true;
}
}   // namespace ns_TESWorldSpace_GetMaxHeightAtPoint

// @f4 0x140497b20  shared/tesforms/world/TESWorldSpace.cpp:3993
namespace ns_TESWorldSpace_EnumReferencesCloseToPoint {

inline int GetCellCoordinate(float afCoordinate)
{
    float fFloor = (float)(int)afCoordinate;
    return (int)(afCoordinate - fFloor >= 0.0f ? fFloor : fFloor - 1.0f) >> 12;

}

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
    void EnumReferencesCloseToPoint(const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
                                    bool (*apfnEnumFunc)(TESObjectREFR*, __int64), __int64 aiEnumData);

    static unsigned int GetCellKey(int aiX, int aiY) { return ((int)(short)aiX << 16) | (unsigned short)aiY; }

    unsigned char Data[0x70];
    TESObjectCELL* pPersistentCell;
};

// src: PC_PDB_2019 0x140497b20
void TESWorldSpace::EnumReferencesCloseToPoint(const NiPoint3& aPoint1, float afRadius1, const NiPoint3& aPoint2, float afRadius2,
                                               bool (*apfnEnumFunc)(TESObjectREFR*, __int64), __int64 aiEnumData)
{
    if (!apfnEnumFunc)
        return;

    int iSize = 0;
    int iX = GetCellCoordinate(aPoint1.x);
    int iY = GetCellCoordinate(aPoint1.y);
    TESObjectCELL* pCell = GetCellFromKey(GetCellKey(iX, iY));
    if (pCell && !pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
        return;

    int iFound;
    do {
        iSize += 2;
        --iX;
        --iY;
        iFound = 0;
        for (int i = 0; i < iSize; ++i, ++iX) {
            pCell = GetCellFromKey(GetCellKey(iX, iY));
            if (pCell
                && (afRadius1 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint2) < afRadius2)) {
                ++iFound;
                if (!pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
        for (int i = 0; i < iSize; ++i, ++iY) {
            pCell = GetCellFromKey(GetCellKey(iX, iY));
            if (pCell
                && (afRadius1 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint2) < afRadius2)) {
                ++iFound;
                if (!pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
        for (int i = 0; i < iSize; ++i, --iX) {
            pCell = GetCellFromKey(GetCellKey(iX, iY));
            if (pCell
                && (afRadius1 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint2) < afRadius2)) {
                ++iFound;
                if (!pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
        for (int i = 0; i < iSize; ++i, --iY) {
            pCell = GetCellFromKey(GetCellKey(iX, iY));
            if (pCell
                && (afRadius1 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint1) < afRadius1)
                && (afRadius2 == FLT_MAX || pCell->GetDistanceFromPoint(aPoint2) < afRadius2)) {
                ++iFound;
                if (!pCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData))
                    return;
            }
        }
    } while (iFound);

    if (pPersistentCell)
        pPersistentCell->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
}
}   // namespace ns_TESWorldSpace_EnumReferencesCloseToPoint

// @f4 0x14049bba0  shared/tesforms/world/TESWorldSpace.cpp:3536
struct Object
{
    float x;
    float y;
    float z;
    float radius;
    void* target;
};

struct Other
{
    uint8_t unknown000[0xd0];
    __m128 position;
};

bool FindClosestPerchFunctor_operator_call(Object* object, Other* other)
{
    __m128 objectPosition;
    objectPosition.m128_f32[0] = object->x;
    objectPosition.m128_f32[1] = object->y;
    objectPosition.m128_f32[2] = object->z;
    __m128 difference = _mm_sub_ps(other->position, objectPosition);
    float distanceSquared = difference.m128_f32[0] * difference.m128_f32[0] +
                            difference.m128_f32[1] * difference.m128_f32[1] +
                            difference.m128_f32[2] * difference.m128_f32[2];
    if (distanceSquared < object->radius)
    {
        object->radius = distanceSquared;
        object->target = other;
    }
    return true;
}
