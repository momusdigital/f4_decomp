// Functions of gamebryo/corelibs/niparticle/NiPSysPositionModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c76ee0  gamebryo/corelibs/niparticle/NiPSysPositionModifier.cpp:25
struct NiPSysPositionModifier;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct NiPSysPositionModifier
{
	void** pVtable;
};

extern void* NiPSysPositionModifier_vftable[];
void NiPSysModifier_ctor_BSFixedString(NiPSysPositionModifier*, const BSFixedString&, unsigned int);

NiPSysPositionModifier* NiPSysPositionModifier_ctor_char(NiPSysPositionModifier* apThis, const char* pcName)
{
	NiPSysModifier_ctor_BSFixedString(apThis, BSFixedString(pcName), 0x1770);
	apThis->pVtable = NiPSysPositionModifier_vftable;
	return apThis;
}
