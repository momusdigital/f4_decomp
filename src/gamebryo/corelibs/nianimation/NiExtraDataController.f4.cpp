// Functions of gamebryo/corelibs/nianimation/NiExtraDataController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/NiTimeController.h"

// @f4 0x141c550a0  gamebryo/corelibs/nianimation/NiExtraDataController.cpp:35



// src: PC_PDB_2019 (class name; destructor bound)
class BSFixedString {
public:
    ~BSFixedString();
    uint8_t pad00[0x8];
};

// src: PC_PDB_2019 (class name); layout src: reasoned (the destructor's code)
class NiExtraDataController : public NiTimeController {
public:
    ~NiExtraDataController();
    NiPointer<NiRefObject> unk48;  // src: reasoned (offset)
    BSFixedString unk50;  // src: reasoned (offset)
    NiPointer<NiRefObject> unk58;  // src: reasoned (offset)
};

// Destroys the members in reverse order.  src: PC_PDB_2019 0x141c550a0
NiExtraDataController::~NiExtraDataController()
{
}
