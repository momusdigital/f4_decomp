#include "f4_common.h"

namespace Scaleform {
namespace GFx {

class DisplayObject {
    char pad[144];
};

namespace AS3 {
namespace Instances {
namespace fl_events {

class EventDispatcher {
    virtual void _reserved() = 0;
    char pad[80];
};

} // namespace fl_events

namespace fl_display {

class DisplayObject : public fl_events::EventDispatcher {
    void* pLoaderInfo;                       // offset 88
    ::Scaleform::GFx::DisplayObject* pDispObj; // offset 96 (0x60)
    void* pReleaseProxy;                     // offset 104

public:
    virtual ::Scaleform::GFx::DisplayObject* CreateStageObject();
};

// src: PC_PDB_2019 0x142250340
::Scaleform::GFx::DisplayObject*
DisplayObject::CreateStageObject()
{
    return pDispObj;
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
