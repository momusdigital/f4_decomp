#include "f4_common.h"
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace GFx {
class DisplayObjectBase;
class TextField;
namespace Text {
class EditorKit;
}
}
namespace Render {
class TreeNode;
class TreeText;
namespace Text {
class DocView;
class StyledText;
}
}
}
namespace Scaleform {
namespace GFx {
namespace Text {
class EditorKit {
public:
    unsigned __int64 GetCursorPos() const;
    void SetCursorPos(unsigned __int64, bool);
};
}
class DisplayObjectBase {
public:
    ::Scaleform::Render::TreeNode * GetRenderNode() const;
};
class TextField {
public:
    void ReplaceTextA(wchar_t const * ptext, unsigned __int64 beginPos, unsigned __int64 endPos, unsigned __int64 textLen);
};
}
namespace Render {
namespace Text {
class DocView {
public:
    unsigned __int64 ReplaceTextA(wchar_t const *, unsigned __int64, unsigned __int64, unsigned __int64);
};
class StyledText {
public:
    unsigned __int64 GetLength() const;
};
}
class TreeText {
public:
    void NotifyLayoutChanged();
};
}
}

// src: PC_PDB_2019 0x1422975f0
void Scaleform::GFx::TextField::ReplaceTextA(wchar_t const * ptext, unsigned __int64 beginPos, unsigned __int64 endPos, unsigned __int64 textLen)
{
    uint8_t *self = (uint8_t *)this;
    wchar_t * a1 = (wchar_t *)ptext;
    uint8_t TVar1;
    uint64_t _Var2;
    uint64_t _Var3;
    int64_t *v4;
    uint8_t *this_00;

    ((::Scaleform::Render::Text::DocView *)(*(uint8_t **)(self + 0xe0)))->ReplaceTextA((wchar_t const *)(a1), beginPos, endPos, textLen);
    if (*(int64_t *)(*(int64_t *)(self + 0xe0) + 0xd8) != 0) {
        _Var2 = ((::Scaleform::Render::Text::StyledText *)(*(uint8_t **)(*(int64_t *)(self + 0xe0) + 0x10)))->GetLength();
        _Var3 = ((::Scaleform::GFx::Text::EditorKit *)(*(uint8_t **)(*(int64_t *)(self + 0xe0) + 0xd8)))->GetCursorPos();
        if (_Var3 > _Var2) {
            ((::Scaleform::GFx::Text::EditorKit *)(*(uint8_t **)(*(int64_t *)(self + 0xe0) + 0xd8)))->SetCursorPos(_Var2, false);
        }
    }
    TVar1 = self[0x6d];
    if (TVar1 != (uint8_t)0x0) {
        v4 = (int64_t *)(**(vfunc_t **)(*(int64_t *)(self + (uint64_t)(uint8_t)TVar1 * 4) + 0x20)) (self + (uint64_t)(uint8_t)TVar1 * 4);
        (*(vfunc_t *)(*(vfunc_t **)(*v4 + 0x100)))(v4);
    }
    TVar1 = self[0x6d];
    *(uint32_t *)(self + 0xfc) = *(uint32_t *)(self + 0xfc) | 0x10000;
    if (TVar1 != (uint8_t)0x0) {
        v4 = (int64_t *)(**(vfunc_t **)(*(int64_t *)(self + (uint64_t)(uint8_t)TVar1 * 4) + 0x20)) (self + (uint64_t)(uint8_t)TVar1 * 4);
        (*(vfunc_t *)(*(vfunc_t **)(*v4 + 0xc0)))(v4);
    }
    this_00 = ((uint8_t *)(((::Scaleform::GFx::DisplayObjectBase *)(self))->GetRenderNode()));
    ((::Scaleform::Render::TreeText *)(this_00))->NotifyLayoutChanged();
    return;
}
