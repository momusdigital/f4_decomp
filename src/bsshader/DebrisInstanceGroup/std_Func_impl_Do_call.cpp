#include "f4_common.h"
#include <functional>

class PassGeometry;
class PassAccumulator;
class BSShaderProperty {
public:
    class RenderPassArray;
    struct Dispatch {
        void* earlierSlots[44];
        RenderPassArray* (*buildPasses)(BSShaderProperty*, PassGeometry*, unsigned int, PassAccumulator*);
    };
    const Dispatch* dispatch;
};

struct DebrisPassState {
    char prefix[0x138];
    BSShaderProperty* property;
    char beforeGeometry[0x48];
    PassGeometry* geometry;
    template<class Callback>
    void Bind(Callback& callback, unsigned int& flags, PassAccumulator*& accumulator);
};

// src: PC_PDB_2019 0x142839650
template<class Callback>
void DebrisPassState::Bind(Callback& callback, unsigned int& flags, PassAccumulator*& accumulator)
{
    callback = [this, &flags, &accumulator]() -> BSShaderProperty::RenderPassArray* {
        auto currentProperty = property;
        auto currentGeometry = geometry;
        return currentProperty->dispatch->buildPasses(currentProperty, currentGeometry, flags, accumulator);
    };
}

typedef std::function<BSShaderProperty::RenderPassArray*()> RenderPassCallback;
template void DebrisPassState::Bind(RenderPassCallback&, unsigned int&, PassAccumulator*&);
