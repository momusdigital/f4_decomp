#include "f4_common.h"
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
namespace hks {
class CompilerLexer;
class CompilerReader;
}
}
namespace hkbInternal {
namespace hks {
class CompilerLexer {
protected:
    void skipNewline(char c);
    static int isNewline(char);
};
class CompilerReader {
public:
    void skipNext();
    char peekNext() const;
    int hasMore() const;
};
}
}

// src: PC_PDB_2019 0x141a1f440
void hkbInternal::hks::CompilerLexer::skipNewline(char c)
{
    uint8_t *self = (uint8_t *)this;
    char v1;
    int v2;
    uint32_t s18 [4];

    v2 = ((::hkbInternal::hks::CompilerReader *)((uint8_t *)(self + 0x28)))->hasMore();
    if (v2 != 0) {
        v1 = ((::hkbInternal::hks::CompilerReader *)((uint8_t *)(self + 0x28)))->peekNext();
        v2 = ::hkbInternal::hks::CompilerLexer::isNewline(v1);
        if ((v2 != 0) && (v1 != c)) {
            ((::hkbInternal::hks::CompilerReader *)((uint8_t *)(self + 0x28)))->skipNext();
        }
        if (0x7fffffff <= *(uint32_t *)(self + 0x58)) {
            s18[0] = 0x400024;
            (**(vfunc_t **)(**(int64_t **)(self + 0x88) + 0x10)) (*(int64_t **)(self + 0x88),"chunk has too many lines",s18);
        }
        *(int *)(self + 0x58) = *(int *)(self + 0x58) + 1;
    }
    return;
}
