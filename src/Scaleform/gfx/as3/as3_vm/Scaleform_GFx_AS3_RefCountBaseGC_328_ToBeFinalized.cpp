#include "f4_common.h"

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int STAT>
class RefCountBaseGC {
    uint8_t pad_00[0x20];
    unsigned long RefCount;

    bool ToBeFinalized() const;
};

// src: PC_PDB_2019 0x1420d8cf0
template <int STAT>
bool RefCountBaseGC<STAT>::ToBeFinalized() const {
    return (RefCount & (1u << 22)) != 0;
}

template bool RefCountBaseGC<328>::ToBeFinalized() const;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
