#include "f4_common.h"

namespace BSScript {
class Object;
class Variable;
}
void BSScript_Variable_FromObject_ObjectTypeInfo(uint8_t *self, uint8_t *a1, uint8_t *a2);
namespace BSScript {
class Object {
public:
    void IncRef();
};
class Variable {
    friend void ::BSScript_Variable_FromObject_ObjectTypeInfo(uint8_t *self, uint8_t *a1, uint8_t *a2);
private:
    void Cleanup();
};
}

extern __declspec(thread) uint32_t etMemContextS;

uint64_t BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint8_t *, uint8_t *, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void BSScript_Variable_FromObject_ObjectTypeInfo(uint8_t *self, uint8_t *apValue, uint8_t *apVarType)
{
    uint64_t *objectTypeInfo;
    uint8_t home_8[8];

    MemoryContextScope ctx0(0x12);
    ((::BSScript::Variable *)(self))->Cleanup();
    objectTypeInfo = (uint64_t *)BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(home_8,apVarType,false);
    *(uint64_t *)self = *objectTypeInfo;
    if (self + 8 != (uint8_t *)0x0) {
        *(uint64_t *)(self + 8) = *(uint64_t *)apValue;
        if (*(uint8_t **)apValue != (uint8_t *)0x0) {
            ((::BSScript::Object *)(*(uint8_t **)apValue))->IncRef();
        }
    }
    return;
}
