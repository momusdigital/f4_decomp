#include "f4_common.h"
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace GFx {
class TextField;
}
namespace Render {
namespace Text {
class ParagraphFormat;
class StyledText;
class TextFormat;
}
}
}
namespace Scaleform {
namespace GFx {
class TextField {
public:
    void GetInitialFormats(::Scaleform::Render::Text::TextFormat *, ::Scaleform::Render::Text::ParagraphFormat *);
    void SetInitialFormatsAsDefault();
};
}
namespace Render {
namespace Text {
class ParagraphFormat {
public:
    void InitByDefaultValues();
};
class StyledText {
public:
    void SetDefaultParagraphFormat(::Scaleform::Render::Text::ParagraphFormat const &);
    void SetDefaultTextFormat(::Scaleform::Render::Text::TextFormat const &);
};
class TextFormat {
public:
    void InitByDefaultValues();
};
}
}
}

extern int64_t * Scaleform_Memory_pGlobalHeap;
uint8_t Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(uint8_t *, uint8_t *);
void Scaleform_Render_Text_ParagraphFormat_dtor(uint8_t *);
void Scaleform_Render_Text_TextFormat_dtor(uint8_t *);
uint8_t * Scaleform_Render_Text_ParagraphFormat_operator_assign(uint8_t *, uint8_t *);

uint8_t * Scaleform_Render_Text_ParagraphFormat_Merge(uint8_t *, uint8_t *, uint8_t *);
uint8_t * Scaleform_Render_Text_TextFormat_Merge(uint8_t *, uint8_t *, uint8_t *);
uint8_t * Scaleform_Render_Text_TextFormat_operator_assign(uint8_t *, uint8_t *);

inline bool TestBit11(uint8_t *p)
{
    return (*(uint16_t *)(p + 0x80) >> 0xb) & 1;
}

// src: PC_PDB_2019 0x1422986d0
void Scaleform::GFx::TextField::SetInitialFormatsAsDefault()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *v3;
    struct { uint64_t f0; uint32_t f1; uint64_t f2; uint64_t f3; uint32_t f4; } defaultParagraphFmt;
    struct { uint64_t f0; uint32_t f1; uint64_t f2; uint64_t f3; uint32_t f4; } eParagraphFmt;
    uint8_t defaultTextFmt[80];
    uint8_t eTextFmt[80];
    uint8_t s58[80];

    v1 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x78)))(Scaleform_Memory_pGlobalHeap,self);
    Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(defaultTextFmt,v1);
    defaultParagraphFmt.f0 = 0;
    defaultParagraphFmt.f1 = 1;
    defaultParagraphFmt.f2 = 0;
    defaultParagraphFmt.f3 = 0;
    defaultParagraphFmt.f4 = 0;
    v2 = *(uint8_t **)(*(int64_t *)(*(int64_t *)(self + 0xe0) + 0x10) + 0x38);
    v3 = *(uint8_t **)(*(int64_t *)(*(int64_t *)(self + 0xe0) + 0x10) + 0x30);
    if (!TestBit11(*(uint8_t **)(self + 0xd8))) {
        ((::Scaleform::GFx::TextField *)(self))->GetInitialFormats((::Scaleform::Render::Text::TextFormat *)(defaultTextFmt), (::Scaleform::Render::Text::ParagraphFormat *)((uint8_t *)&defaultParagraphFmt.f0));
        if (v2 != (uint8_t *)0x0) {
            v2 = Scaleform_Render_Text_TextFormat_Merge(v2,eTextFmt,defaultTextFmt);
            Scaleform_Render_Text_TextFormat_operator_assign(defaultTextFmt,v2);
            Scaleform_Render_Text_TextFormat_dtor(eTextFmt);
        }
        if (v3 != (uint8_t *)0x0) {
            v3 = Scaleform_Render_Text_ParagraphFormat_Merge(v3,(uint8_t *)&eParagraphFmt.f0,(uint8_t *)&defaultParagraphFmt.f0);
            Scaleform_Render_Text_ParagraphFormat_operator_assign((uint8_t *)&defaultParagraphFmt.f0,v3);
            Scaleform_Render_Text_ParagraphFormat_dtor((uint8_t *)&eParagraphFmt.f0);
        }
    }
    else {
        if (v2 != (uint8_t *)0x0) {
            Scaleform_Render_Text_TextFormat_operator_assign(defaultTextFmt,v2);
        }
        if (v3 != (uint8_t *)0x0) {
            Scaleform_Render_Text_ParagraphFormat_operator_assign((uint8_t *)&defaultParagraphFmt.f0,v3);
        }
        v1 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(*Scaleform_Memory_pGlobalHeap + 0x78)))(Scaleform_Memory_pGlobalHeap,self);
        Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(eTextFmt,v1);
        eParagraphFmt.f0 = 0;
        eParagraphFmt.f1 = 1;
        eParagraphFmt.f2 = 0;
        eParagraphFmt.f3 = 0;
        eParagraphFmt.f4 = 0;
        ((::Scaleform::Render::Text::TextFormat *)(eTextFmt))->InitByDefaultValues();
        ((::Scaleform::Render::Text::ParagraphFormat *)((uint8_t *)&eParagraphFmt.f0))->InitByDefaultValues();
        v2 = Scaleform_Render_Text_TextFormat_Merge(eTextFmt,s58,defaultTextFmt);
        Scaleform_Render_Text_TextFormat_operator_assign(defaultTextFmt,v2);
        Scaleform_Render_Text_TextFormat_dtor(s58);
        v3 = Scaleform_Render_Text_ParagraphFormat_Merge((uint8_t *)&eParagraphFmt.f0,s58,(uint8_t *)&defaultParagraphFmt.f0);
        Scaleform_Render_Text_ParagraphFormat_operator_assign((uint8_t *)&defaultParagraphFmt.f0,v3);
        Scaleform_Render_Text_ParagraphFormat_dtor(s58);
        Scaleform_Render_Text_ParagraphFormat_dtor((uint8_t *)&eParagraphFmt.f0);
        Scaleform_Render_Text_TextFormat_dtor(eTextFmt);
    }
    ((::Scaleform::Render::Text::StyledText *)(*(uint8_t **)(*(int64_t *)(self + 0xe0) + 0x10)))->SetDefaultTextFormat(*(::Scaleform::Render::Text::TextFormat const *)(defaultTextFmt));
    *(uint32_t *)(self + 0xfc) = *(uint32_t *)(self + 0xfc) | 0x10000;
    ((::Scaleform::Render::Text::StyledText *)(*(uint8_t **)(*(int64_t *)(self + 0xe0) + 0x10)))->SetDefaultParagraphFormat(*(::Scaleform::Render::Text::ParagraphFormat const *)((uint8_t *)&defaultParagraphFmt.f0));
    *(uint32_t *)(self + 0xfc) = *(uint32_t *)(self + 0xfc) | 0x10000;
    Scaleform_Render_Text_ParagraphFormat_dtor((uint8_t *)&defaultParagraphFmt.f0);
    Scaleform_Render_Text_TextFormat_dtor(defaultTextFmt);
    return;
}
