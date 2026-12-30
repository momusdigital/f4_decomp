#include "f4_common.h"
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace GFx {
class ASConstString;
class ASString;
class TextField;
namespace AS3 {
class Value;
namespace Instances {
namespace fl_text {
class TextField;
}
}
}
namespace Text {
class EditorKit;
}
}
namespace Render {
namespace Text {
class DocView;
class ParagraphFormat;
class TextFormat;
}
}
}
namespace Scaleform { namespace UTF8Util { unsigned __int64 DecodeString(wchar_t *, char const *, __int64); }}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_text {
class TextField {
public:
    void replaceSelectedText(::Scaleform::GFx::AS3::Value const & result, ::Scaleform::GFx::ASString const & value);
};
}
}
}
namespace Text {
class EditorKit {
public:
    void SetCursorPos(unsigned __int64, bool);
};
}
class ASConstString {
public:
    unsigned int GetLength() const;
};
class TextField {
public:
    bool HasStyleSheet() const;
    void ReplaceTextA(wchar_t const *, unsigned __int64, unsigned __int64, unsigned __int64);
    void SetDirtyFlag();
};
}
namespace Render {
namespace Text {
class DocView {
public:
    void SetParagraphFormat(::Scaleform::Render::Text::ParagraphFormat const &, unsigned __int64, unsigned __int64);
    void SetTextFormat(::Scaleform::Render::Text::TextFormat const &, unsigned __int64, unsigned __int64);
};
}
}
}

extern int64_t * Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Text_ParagraphFormat_dtor(uint8_t *);
void Scaleform_Render_Text_TextFormat_dtor(uint8_t *);

template <class T> inline T PMin(T a, T b) { return (a < b) ? a : b; }
template <class T> inline T PMax(T a, T b) { return (b < a) ? a : b; }

struct Sel {
    uint8_t pad[0x38];
    uint64_t a;
    uint64_t b;
    uint64_t Begin() const { return PMin(a, b); }
    uint64_t End() const { return PMax(a, b); }
};

// src: PC_PDB_2019 0x1423b7500
void Scaleform::GFx::AS3::Instances::fl_text::TextField::replaceSelectedText(::Scaleform::GFx::AS3::Value const & result, ::Scaleform::GFx::ASString const & value)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&result;
    uint8_t * a2 = (uint8_t *)&value;
    uint8_t *v1;
    uint8_t *v2;
    uint64_t _Var3;
    uint8_t *this_00;
    uint8_t *this_01;
    uint8_t *this_02;
    bool v6;
    uint32_t v7;
    wchar_t *v8;
    uint64_t v9;
    uint64_t v10;
    wchar_t buf [1024];

    this_00 = *(uint8_t **)(self + 0x60);
    v6 = ((::Scaleform::GFx::TextField *)(this_00))->HasStyleSheet();
    if (!v6) {
        this_01 = *(uint8_t **)(*(int64_t *)(*(int64_t *)(this_00 + 0xe0) + 0x10) + 0x38);
        if (this_01 != (uint8_t *)0x0) {
            *(int *)(this_01 + 8) = *(int *)(this_01 + 8) + 1;
        }
        this_02 = *(uint8_t **)(*(int64_t *)(*(int64_t *)(this_00 + 0xe0) + 0x10) + 0x30);
        if (this_02 != (uint8_t *)0x0) {
            *(int *)(this_02 + 8) = *(int *)(this_02 + 8) + 1;
        }
        v7 = ((::Scaleform::GFx::ASConstString *)(a2))->GetLength();
        v9 = (*(Sel **)(*(int64_t *)(*(int64_t *)(this_00 + 0xe0) + 0xd8) + 0x10))->Begin();
        v10 = (*(Sel **)(*(int64_t *)(*(int64_t *)(this_00 + 0xe0) + 0xd8) + 0x10))->End();
        if (v7 < 0x400) {
            ::Scaleform::UTF8Util::DecodeString(buf, (char const *)((char *)**(uint64_t **)a2), -1);
            ((::Scaleform::GFx::TextField *)(this_00))->ReplaceTextA((wchar_t const *)(buf), v9, v10, 0xffffffffffffffff);
        }
        else {
            v8 = (wchar_t *)(*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x50)))(Scaleform_Memory_pGlobalHeap,(uint64_t)(v7 + 1) * 2,0);
            ::Scaleform::UTF8Util::DecodeString(v8, (char const *)((char *)**(uint64_t **)a2), -1);
            ((::Scaleform::GFx::TextField *)(this_00))->ReplaceTextA((wchar_t const *)(v8), v9, v10, 0xffffffffffffffff);
            (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,v8);
        }
        _Var3 = v9 + v7;
        ((::Scaleform::GFx::Text::EditorKit *)(*(uint8_t **)(*(int64_t *)(this_00 + 0xe0) + 0xd8)))->SetCursorPos(_Var3, false);
        if (this_02 != (uint8_t *)0x0) {
            ((::Scaleform::Render::Text::DocView *)(*(uint8_t **)(this_00 + 0xe0)))->SetParagraphFormat(*(::Scaleform::Render::Text::ParagraphFormat const *)(this_02), v9, _Var3);
        }
        if (this_01 != (uint8_t *)0x0) {
            ((::Scaleform::Render::Text::DocView *)(*(uint8_t **)(this_00 + 0xe0)))->SetTextFormat(*(::Scaleform::Render::Text::TextFormat const *)(this_01), v9, _Var3);
        }
        ((::Scaleform::GFx::TextField *)(this_00))->SetDirtyFlag();
        if (this_02 != (uint8_t *)0x0) {
            v1 = this_02 + 8;
            *(int *)v1 = *(int *)v1 + -1;
            if (*(int *)v1 == 0) {
                Scaleform_Render_Text_ParagraphFormat_dtor(this_02);
                (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,this_02);
            }
        }
        if (this_01 != (uint8_t *)0x0) {
            v2 = this_01 + 8;
            *(int *)v2 = *(int *)v2 + -1;
            if (*(int *)v2 == 0) {
                Scaleform_Render_Text_TextFormat_dtor(this_01);
                (*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x60)))(Scaleform_Memory_pGlobalHeap,this_01);
            }
        }
    }
    return;
}
