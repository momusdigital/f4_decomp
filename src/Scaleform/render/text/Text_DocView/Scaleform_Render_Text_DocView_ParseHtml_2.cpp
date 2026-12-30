#include "f4_common.h"
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace Render {
namespace Text {
class StyledText;
}
}
}
namespace Scaleform { unsigned __int64 SFwcslen(wchar_t const *); }
void Scaleform_Render_Text_DocView_ParseHtml_wchar_t(uint8_t *self,wchar_t *a1,uint64_t a2,bool a3, uint8_t *a4,uint8_t *a5,uint8_t *a6,uint8_t *a7);
namespace Scaleform {
namespace Render {
namespace Text {
class StyledText {
public:
    void Clear();
};
}
}
}

bool Scaleform_Render_Text_StyledText_ParseHtml_wchar_t(uint8_t *, wchar_t *, uint64_t, uint8_t *, bool, bool, uint8_t *, uint8_t *, uint8_t *);

void Scaleform_Render_Text_DocView_ParseHtml_wchar_t(uint8_t *self,wchar_t *pwStr,uint64_t strLen,bool condenseWhite, uint8_t *pimgInfoArr,uint8_t *pstyleMgr,uint8_t *txtFmt,uint8_t *paraFmt)
{
    ((::Scaleform::Render::Text::StyledText *)(*(uint8_t **)(self + 0x10)))->Clear();
    if (strLen == 0xffffffffffffffff) {
        strLen = ::Scaleform::SFwcslen((wchar_t const *)(pwStr));
    }
    Scaleform_Render_Text_StyledText_ParseHtml_wchar_t(*(uint8_t **)(self + 0x10),pwStr,strLen,pimgInfoArr,(bool)((uint8_t)self[0x148] >> 2 & 1) ,condenseWhite,pstyleMgr,txtFmt,paraFmt);

    (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 8)))(self,0x106);
    return;
}
