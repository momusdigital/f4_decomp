#include "f4_common.h"

class HksDynVec;
class LocalHksDynVec;
namespace hkbInternal {
namespace hks {
class CodeGenerator;
}
}
namespace hkbInternal { namespace hks { unsigned int SET_INSN_OPCODE(unsigned int, unsigned int); }}
namespace hkbInternal {
namespace hks {
class CodeGenerator {
public:
    class ExpDescription;
    class FunctionGenerationState;
public:
    virtual void onReturnListEnd(unsigned int numExpressions);
protected:
    ::hkbInternal::hks::CodeGenerator::FunctionGenerationState & getTopFun() const;
    unsigned int & getTopFunInst(unsigned int) const;
    ::hkbInternal::hks::CodeGenerator::ExpDescription & getTopExp() const;
    void appendReturn(unsigned int, unsigned int);
    void fixExpressionToNextRegister(::hkbInternal::hks::CodeGenerator::ExpDescription &);
    int hasMultipleReturn(::hkbInternal::hks::CodeGenerator::ExpDescription const &) const;
    void updateReturnCount(::hkbInternal::hks::CodeGenerator::ExpDescription const &, int);
    unsigned int fixExpressionToAnyRegister(::hkbInternal::hks::CodeGenerator::ExpDescription &);
};
}
}
class HksDynVec {
public:
    void decrement();
};
class LocalHksDynVec {
public:
    void decrement();
};

uint8_t * hkbInternal_hks_CodeGenerator_getExpStack(uint8_t *);

void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(uint8_t *);

// src: PC_PDB_2019 0x141a23dd0
void hkbInternal::hks::CodeGenerator::onReturnListEnd(unsigned int numExpressions)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    int v1;
    uint32_t v2;
    uint8_t *v3;
    uint32_t *v4;
    uint32_t *v5;
    uint8_t *v6;
    uint8_t *this_01;

    v3 = ((uint8_t *)&(((::hkbInternal::hks::CodeGenerator *)(self))->getTopExp()));
    v1 = ((::hkbInternal::hks::CodeGenerator *)(self))->hasMultipleReturn(*(::hkbInternal::hks::CodeGenerator::ExpDescription const *)(v3));
    if (v1 != 0) {
        ((::hkbInternal::hks::CodeGenerator *)(self))->updateReturnCount(*(::hkbInternal::hks::CodeGenerator::ExpDescription const *)(v3), -1);
        if ((*(int *)v3 == 0xe) && (numExpressions == 1)) {
            v2 = *(uint32_t *)(v3 + 8);
            v4 = ((uint32_t *)&(((::hkbInternal::hks::CodeGenerator *)(self))->getTopFunInst(v2)));
            v5 = ((uint32_t *)&(((::hkbInternal::hks::CodeGenerator *)(self))->getTopFunInst(v2)));
            v2 = ::hkbInternal::hks::SET_INSN_OPCODE(*v4, 0x25);
            *v5 = v2;
        }
        v6 = ((uint8_t *)&(((::hkbInternal::hks::CodeGenerator *)(self))->getTopFun()));
        numExpressions = 0xffffffff;
    }
    else {
        if (numExpressions == 1) {
            v2 = ((::hkbInternal::hks::CodeGenerator *)(self))->fixExpressionToAnyRegister(*(::hkbInternal::hks::CodeGenerator::ExpDescription *)(v3));
            goto LAB;
        }
        ((::hkbInternal::hks::CodeGenerator *)(self))->fixExpressionToNextRegister(*(::hkbInternal::hks::CodeGenerator::ExpDescription *)(v3));
        v6 = ((uint8_t *)&(((::hkbInternal::hks::CodeGenerator *)(self))->getTopFun()));
    }
    v2 = *(uint32_t *)(v6 + 0xe88);
LAB:
    ((::hkbInternal::hks::CodeGenerator *)(self))->appendReturn(v2, numExpressions);
    this_01 = hkbInternal_hks_CodeGenerator_getExpStack(self);
    ((::HksDynVec *)(this_01))->decrement();
    v6 = ((uint8_t *)&(((::hkbInternal::hks::CodeGenerator *)(self))->getTopFun()));
    this_00 = *(uint8_t **)(v6 + 0x1d50);
    ((::LocalHksDynVec *)((uint8_t *)(v6 + 0x17c0)))->decrement();
    hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(this_00);
    return;
}
