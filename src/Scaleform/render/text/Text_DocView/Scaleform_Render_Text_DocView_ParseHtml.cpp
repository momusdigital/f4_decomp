#include "f4_common.h"
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace Render {
namespace Text {
class StyledText;
}
}
}
void Scaleform_Render_Text_DocView_ParseHtml_char(uint8_t *self,char *a1,uint64_t a2,bool a3, uint8_t *a4,uint8_t *a5,uint8_t *a6,uint8_t *a7);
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

bool Scaleform_Render_Text_StyledText_ParseHtml_char(uint8_t *, char *, uint64_t, uint8_t *, bool, bool, uint8_t *, uint8_t *, uint8_t *);

void Scaleform_Render_Text_DocView_ParseHtml_char(uint8_t *self,char *putf8Str,uint64_t utf8Len,bool condenseWhite, uint8_t *pimgInfoArr,uint8_t *pstyleMgr,uint8_t *txtFmt,uint8_t *paraFmt)
{
    ((::Scaleform::Render::Text::StyledText *)(*(uint8_t **)(self + 0x10)))->Clear();
    if (utf8Len == 0xffffffffffffffff) {
        utf8Len = 0xffffffffffffffff;
        do {
            utf8Len = utf8Len + 1;
        } while (putf8Str[utf8Len] != '\0');
    }
    Scaleform_Render_Text_StyledText_ParseHtml_char(*(uint8_t **)(self + 0x10),putf8Str,utf8Len,pimgInfoArr,(bool)((uint8_t)self[0x148] >> 2 & 1) ,condenseWhite,pstyleMgr,txtFmt,paraFmt);

    (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 8)))(self,0x106);
    return;
}
