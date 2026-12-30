// Functions of game/ai/combat/CombatPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "types/CombatPathingRequest.h"

// @f4 0x1411dcdf0  game/ai/combat/CombatPath.cpp:1227
extern float fFlightLandingSearchRadiusBaseDefault_uValue_str;

class CombatPath;

class CombatPathRequestLanding
{
public:
    CombatPathingRequest* vft;
    uint32_t hLandingRef;
    float fHeading;
    uint32_t eLandingType;
    float fSearchRadius;
public:
    void SetupRequest(CombatPath* apPath);
};

class CombatObject
{
public:
    void* vft;
    uint64_t unk08;
};

class CombatPath : public CombatObject
{
public:
    uint32_t hActor;
};

__forceinline void SetupRequestImpl(CombatPathRequestLanding* initial, CombatPath* apPath,
                                    CombatPathRequestLanding* request)
{
    void* adapter = initial->vft;
    float heading = initial->fHeading;
    *(uint8_t*)((uint8_t*)adapter + 0x83) &= 0xF7;
    *(uint8_t*)((uint8_t*)adapter + 0x83) |= 4;
    *(uint32_t*)((uint8_t*)adapter + 0x54) = 0;
    *(float*)((uint8_t*)adapter + 0x48) = heading;

    CombatPath* path = *(CombatPath**)((uint8_t*)request->vft + 0x168);
    if (path)
        _InterlockedIncrement((long*)((uint8_t*)path + 8));

    *(uint32_t*)((uint8_t*)path + 0x140) = apPath->hActor;
    *(uint32_t*)((uint8_t*)path + 0x170) = request->eLandingType;
    uint32_t radiusBits = *(uint32_t*)&request->fSearchRadius;
    float defaultRadius = fFlightLandingSearchRadiusBaseDefault_uValue_str;
    *(uint32_t*)((uint8_t*)path + 0x174) = radiusBits;
    *(float*)((uint8_t*)path + 0x178) = defaultRadius;
    bool useHeading = request->fSearchRadius != 0.0f;
    *(bool*)((uint8_t*)path + 0x17e) = useHeading;
    uint32_t handle = request->hLandingRef;
    *(uint32_t*)((uint8_t*)path + 0x160) = handle;
    *(uint32_t*)((uint8_t*)_AddressOfReturnAddress() + 8) = handle;
    *(uint16_t*)((uint8_t*)request->vft + 0xba) |= 1;

    if (_InterlockedDecrement((long*)((uint8_t*)path + 8)) == 0)
    {
        typedef void (__stdcall* DF)(CombatPath*, unsigned int);
        DF fn = *(DF*)*(void**)path;
        fn(path, 1);
    }
}

// src: PC_PDB_2019 0x1411dcdf0  CombatPathRequestLanding::SetupRequest(CombatPath* apPath)
void CombatPathRequestLanding::SetupRequest(CombatPath* apPath)
{
    SetupRequestImpl(this, apPath, this);
}
