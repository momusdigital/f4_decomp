// Functions of bsanimation/BSSubBehaviorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1414b0010  bsanimation/BSSubBehaviorUtils.cpp:85
// src: reasoned layout: two 32-bit values
struct Pair {
    unsigned int first;   // 00
    unsigned int second;  // 04
};

// src: reasoned; true when both values are non-zero. Name unknown.
bool BSSubBehaviorUtils_IDValidForSubGraphData(const Pair* pair)
{
    Pair copy = *pair;
    return copy.first != 0 && copy.second != 0;
}

// @f4 0x1414b0030  bsanimation/BSSubBehaviorUtils.cpp:95
void* BSstristr_BGSModelMaterialSwap(void* object, const char* name);

// src: a string in the executable ("Wrapping"); true when BSstristr_BGSModelMaterialSwap finds that name. Name unknown.
bool BSSubBehaviorUtils_DoesBehaviorWrap(void* object)
{
    return BSstristr_BGSModelMaterialSwap(object, "Wrapping") != 0;
}

// @f4 0x1414b0050  bscore/bsstring.h:957
namespace ns_BSStaticStringT_1024_ctor {
struct Object;

struct Object
{
	char pad00[0x400];
	unsigned __int64 u400;
	unsigned int u408;
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_Set(Object*, unsigned __int64, unsigned int);

Object* BSStaticStringT_1024_ctor(Object* apThis, unsigned __int64 apString)
{
	apThis->u400 = 0;
	apThis->u408 = 0;
	BSStringT_char_1024_FixedLengthMemoryManagementPol_Set(apThis, apString, 0);
	return apThis;
}
}   // namespace ns_BSStaticStringT_1024_ctor

// @f4 0x1414b0080  bscore/bsstring.h:649
namespace ns_BSStringT_char_1024_FixedLengthMemoryManagementPol_ctor {
struct Object;

struct Object
{
	char pad00[0x400];
	unsigned __int64 u400;
	unsigned int u408;
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_Set(Object*, unsigned __int64, unsigned int);

Object* BSStringT_char_1024_FixedLengthMemoryManagementPol_ctor(Object* apThis, unsigned __int64 apString)
{
	apThis->u400 = 0;
	apThis->u408 = 0;
	BSStringT_char_1024_FixedLengthMemoryManagementPol_Set(apThis, apString, 0);
	return apThis;
}
}   // namespace ns_BSStringT_char_1024_FixedLengthMemoryManagementPol_ctor

// @f4 0x1414b00b0  bscore/BSCRC32.h:47
void* BSCRC32_GenerateCRC_char_uint64_ForceCaseMode(void* a, void* b, void* c, void* d, unsigned int e);

// src: reasoned; BSCRC32_GenerateCRC_char_uint64_ForceCaseMode with a zero fifth argument. Name unknown.
void* BSCRC32_GenerateCRC_BSSubBehaviorUtils(void* a, void* b, void* c, void* d)
{
    return BSCRC32_GenerateCRC_char_uint64_ForceCaseMode(a, b, c, d, 0);
}

// @f4 0x142adfc10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSSubBehaviorUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSSubBehaviorUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSSubBehaviorUtils, 0);
}
