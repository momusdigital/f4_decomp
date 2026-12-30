#include "f4_common.h"
#include <string.h>

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct LocalVM {
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct LocalTraits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    LocalTraits* pTraits;
    uint8_t pad30[0x30];

    LocalVM& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

} // namespace fl_events

namespace fl_gfx {

class GamePadAnalogEvent : public fl_events::Event {
public:
    void toString(ASString& result);
};

// Formats GamePadAnalogEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x142416b90
void GamePadAnalogEvent::toString(ASString& result) {
    Value res;
    LocalVM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("GamePadAnalogEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("code")),
        Value(vm.GetStringManager().CreateConstString("controllerIdx")),
        Value(vm.GetStringManager().CreateConstString("xvalue")),
        Value(vm.GetStringManager().CreateConstString("yvalue"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_gfx
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
