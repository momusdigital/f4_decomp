// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "NiPoint3.h"
#include <stdio.h>
#include <type_traits>
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_utility[16 * 4]; }

// @f4 0x14027a120  shared/nvflex/utility.cpp:1429
#pragma push_macro("HK_MASKTOCMP_F")
// This unit's float mask table (the prelude's HK_MASKTOCMP_F hook). Q14: declared 16-byte aligned, in the prelude's own
// extern "C" form, so its rows load with movaps as in the game.
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility


// src: reasoned layout of the integer-space conversion parameters
class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
};

// src: symbol names and reasoned partial layouts
class hknpWorld
{
    std::aligned_storage<0x180, 16>::type worldState;
public:
    hkIntSpaceUtil m_intSpaceUtil;
};

class bhkWorld
{
    std::aligned_storage<0x60, 8>::type worldState;
public:
    hknpWorld* world;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

// src: PC_PDB_2019 (TESObjectREFR::pParentCell at 0xb8)
class PlayerCharacter
{
    std::aligned_storage<0xb8, 8>::type refrState;
public:
    TESObjectCELL* pParentCell;
};

extern PlayerCharacter* pPlayer_2;   // the player singleton
extern const float fHk2BSScaleSC_utility;   // fHk2BSScaleSC (Havok to game units)

namespace NVFlex
{
    // src: PC_PDB_2019 0x14027a120
    void printWorld(const hkAabb16& aabb16)
    {
        PlayerCharacter* player = pPlayer_2;
        if (player)
        {
            TESObjectCELL* cell = player->pParentCell;
            if (cell)
            {
                bhkWorld* havokWorld = cell->GetHavokWorld();
                if (havokWorld)
                {
                    const hknpWorld* world = havokWorld->world;
                    if (world)
                    {
                        const hkIntSpaceUtil& intSpace = world->m_intSpaceUtil;
                        // Q14: the U16->U32 head/tail conversions spelled with one shared zero made before the load
                        // (setConvertHead/TailU16ToU32 each make their own, which swaps two registers)
                        hkIntVector zero;
                        zero.setZero();
                        hkIntVector packedBounds;
                        packedBounds.load<4>(reinterpret_cast<const hkUint32*>(&aabb16));

                        hkAabb bounds;
                        hkIntVector minInts;
                        minInts.setCombineHead16To32(zero, packedBounds);
                        minInts.convertS32ToF32(bounds.m_min);
                        bounds.m_min.mul(intSpace.m_bitScaleInv);
                        bounds.m_min.sub(intSpace.m_bitOffsetLow);

                        hkIntVector maxInts;
                        maxInts.setCombineTail16To32(zero, packedBounds);
                        maxInts.convertS32ToF32(bounds.m_max);
                        bounds.m_max.mul(intSpace.m_bitScaleInv);
                        bounds.m_max.sub(intSpace.m_bitOffsetLow);

                        NiPoint3 min;
                        min.x = fHk2BSScaleSC_utility * bounds.m_min.getComponent(0).getReal();
                        min.y = fHk2BSScaleSC_utility * bounds.m_min.getComponent(1).getReal();
                        min.z = fHk2BSScaleSC_utility * bounds.m_min.getComponent(2).getReal();

                        NiPoint3 max;
                        max.x = fHk2BSScaleSC_utility * bounds.m_max.getComponent(0).getReal();
                        max.y = fHk2BSScaleSC_utility * bounds.m_max.getComponent(1).getReal();
                        max.z = fHk2BSScaleSC_utility * bounds.m_max.getComponent(2).getReal();

                        printf("[(%.3f, %.3f, %.3f), (%.3f, %.3f, %.3f)]",
                               min.x, min.y, min.z, max.x, max.y, max.z);
                        return;
                    }
                }
            }
        }

        printf("[NO WORLD!]");
    }
}
#pragma pop_macro("HK_MASKTOCMP_F")
