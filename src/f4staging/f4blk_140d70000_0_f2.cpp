// src/f4staging/f4blk_140d70000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140d704e0
namespace f4m_140d704e0 {
uint64_t FUN_140e23070(uint64_t, uint32_t);
float FUN_140410b80(uint64_t);
uint64_t FUN_140e3c500(uint64_t, uint64_t);

extern float DAT_142c4b1f4;

uint64_t FUN_140d704e0(uint64_t arg1)
{
    const uint64_t callResult211 = FUN_140e23070((arg1 + 0x128), 0x400);
    if (!(static_cast<uint8_t>(callResult211) == 0)) {
        const float callResult331 = FUN_140410b80(arg1);
        const float value381 = DAT_142c4b1f4;
        if (!(callResult331 == value381)) {
            const uint64_t value471 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
            if (!(value471 == 0)) {
                return FUN_140e3c500(value471, arg1);
            } else {
                return arg1 + 0xd0;
            }
        } else {
            return arg1 + 0xd0;
        }
    } else {
        return arg1 + 0xd0;
    }
}
}   // namespace f4m_140d704e0

// @f4 0x140d70870
namespace f4m_140d70870 {
class NiNode;
class BSLightingShaderProperty;

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual const void* GetViewerStrings();
    virtual NiNode* IsNode();

    unsigned char unmodeledObjectState[8];
    BSFixedString name;
    unsigned char unmodeledSceneState[0xa4];
    float worldBoundRadius;
    unsigned char unmodeledRenderState[0x60];
};

class NiNode : public NiAVObject {
public:
    struct ChildArray {
        const void* vtable;
        NiAVObject** entries;
        uint16_t capacity;
        uint16_t endIndex;
        uint16_t count;
        uint16_t growBy;
    } children;
};

class BSLightingShaderProperty {
public:
    static BSLightingShaderProperty* FindPerPixelLighting(NiNode*);
};

class AIProcess {
public:
    void SetLightingShaderProperty(BSLightingShaderProperty*);
};

class Actor {
public:
    void InitLightingPropertyPtr(NiAVObject* object);

private:
    unsigned char unmodeledReferenceState[0x300];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140d70870
void Actor::InitLightingPropertyPtr(NiAVObject* object) {
    if (currentProcess && object) {
        NiNode* root = object->IsNode();
        BSLightingShaderProperty* lighting = nullptr;
        if (root) {
            NiNode* lightingRoot = nullptr;
            for (unsigned index = 0; index < root->children.endIndex && !lightingRoot; ++index) {
                NiAVObject* child = root->children.entries[index];
                if (child) {
                    const char* name = child->name.QString();
                    if (name && _strnicmp(name, "BIP", 3) != 0) {
                        NiNode* node = child->IsNode();
                        if (node && node->children.endIndex && 0.0f != node->worldBoundRadius) {
                            lighting = BSLightingShaderProperty::FindPerPixelLighting(node);
                            if (lighting) {
                                lightingRoot = node;
                            }
                        }
                    }
                }
            }
            if (!lightingRoot) {
                lightingRoot = root;
            }
            if (!lighting) {
                lighting = BSLightingShaderProperty::FindPerPixelLighting(lightingRoot);
            }
            currentProcess->SetLightingShaderProperty(lighting);
        }
    }
}
}   // namespace f4m_140d70870
