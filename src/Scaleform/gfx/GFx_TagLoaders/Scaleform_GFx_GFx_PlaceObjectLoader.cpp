#include "f4_common.h"

namespace Scaleform {
namespace GFx {
class DataAllocator;
class ExecuteTag;
class LoadProcess;
class PlaceObjectTag;
class Stream;
struct TagInfo;
}
}
namespace Scaleform { namespace GFx { void GFx_PlaceObjectLoader(::Scaleform::GFx::LoadProcess * p, ::Scaleform::GFx::TagInfo const & tagInfo); }}
namespace Scaleform {
namespace GFx {
class DataAllocator {
    friend void ::Scaleform::GFx::GFx_PlaceObjectLoader(::Scaleform::GFx::LoadProcess * p, ::Scaleform::GFx::TagInfo const & tagInfo);
private:
    void * OverflowAlloc(unsigned __int64);
};
class LoadProcess {
public:
    void AddExecuteTag(::Scaleform::GFx::ExecuteTag *);
};
class PlaceObjectTag {
public:
    void CheckForCxForm(unsigned __int64);
    static unsigned __int64 ComputeDataSize(::Scaleform::GFx::Stream *);
};
class Stream {
public:
    int ReadToBuffer(unsigned char *, unsigned int);
};
}
}

void Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_LogParse(uint8_t *, char *, ...);

uint64_t Scaleform_GFx_PlaceObjectTag_ctor(uint8_t *);

// src: PC_PDB_2019 0x142130700
void Scaleform::GFx::GFx_PlaceObjectLoader(::Scaleform::GFx::LoadProcess * p, ::Scaleform::GFx::TagInfo const & tagInfo)
{
    uint8_t * a1 = (uint8_t *)p;
    uint8_t * a2 = (uint8_t *)&tagInfo;
    int64_t v1;
    uint64_t _Var2;
    uint8_t *v3;
    uint64_t v4;
    uint8_t *self;

    Scaleform_GFx_LogBase_Scaleform_GFx_LoadProcess_LogParse((uint8_t *)(a1 + 0x20),"  PlaceObject\n");
    self = *(uint8_t **)(a1 + 0x418);
    if (self == (uint8_t *)0x0) {
        self = a1 + 0x50;
    }
    _Var2 = ::Scaleform::GFx::PlaceObjectTag::ComputeDataSize((::Scaleform::GFx::Stream *)(self));
    v1 = *(int64_t *)(a1 + 0x38);
    v4 = _Var2 + 0x16 & 0xfffffffffffffff8;
    if (!(v4 > *(uint64_t *)(v1 + 0x18))) {
        v3 = *(uint8_t **)(v1 + 0x10);
        *(uint8_t **)(v1 + 0x10) = v3 + v4;
        *(uint64_t *)(v1 + 0x18) = *(uint64_t *)(v1 + 0x18) - v4;
    }
    else {
        v3 = ((uint8_t *)(((::Scaleform::GFx::DataAllocator *)((uint8_t *)(v1 + 0x10)))->OverflowAlloc(v4)));
    }
    if (v3 != (uint8_t *)0x0) {
        v3 = (uint8_t *)Scaleform_GFx_PlaceObjectTag_ctor(v3);
    }
    else {
        v3 = (uint8_t *)0x0;
    }
    ((::Scaleform::GFx::Stream *)(self))->ReadToBuffer((uint8_t *)(v3 + 9), (uint32_t)_Var2);
    ((::Scaleform::GFx::PlaceObjectTag *)(v3))->CheckForCxForm(_Var2);
    ((::Scaleform::GFx::LoadProcess *)(a1))->AddExecuteTag((::Scaleform::GFx::ExecuteTag *)(v3));
    return;
}
