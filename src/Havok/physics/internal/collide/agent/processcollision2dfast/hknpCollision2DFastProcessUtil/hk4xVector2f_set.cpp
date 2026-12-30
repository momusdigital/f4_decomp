#include "hknpCollisionTypes.h"
// src: PC_PDB_2019 0x141915bc0
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_twoPi hkMath_hkSse_twoPi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_atanP0 hkMath_hkSse_D_atanP0
#define hkSse_D_atanP1 hkMath_hkSse_D_atanP1
#define hkSse_D_atanP2 hkMath_hkSse_D_atanP2
#define hkSse_D_atanP3 hkMath_hkSse_D_atanP3
#define hkSse_D_atanP4 hkMath_hkSse_D_atanP4
#define hkSse_D_atanQ1 hkMath_hkSse_D_atanQ1
#define hkSse_D_atanQ2 hkMath_hkSse_D_atanQ2
#define hkSse_D_atanQ3 hkMath_hkSse_D_atanQ3
#define hkSse_D_atanQ4 hkMath_hkSse_D_atanQ4
#define hkSse_D_atanQ5 hkMath_hkSse_D_atanQ5
#define hkSse_D_twoPi hkMath_hkSse_D_twoPi
#define hkSse_D_pi hkMath_hkSse_D_pi
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_signMask hkMath_hkSse_D_signMask
#include "hkPlanarPrelude.h"

namespace HavokError { struct hkFileLine { const char* f; int l; }; }
namespace hkaQuantizedAnimationBuilder { struct Range { hkUint8 d[16]; }; }
namespace hkRadixSort { struct SortData32 { hkUint32 a, b; }; }
namespace hkTaskScheduler { struct TaskInfo { hkUint8 d[24]; }; }
struct hkMassElement { hkUint8 d[80]; };
namespace hknpShapeScalingUtil { struct ShapePair { hkUint8 d[16]; }; }

void (hk4xVector2f::*g_ref)(const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&) = &hk4xVector2f::set;
