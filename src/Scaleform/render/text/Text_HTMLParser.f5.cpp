// Functions of Scaleform/render/text/Text_HTMLParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <ctype.h>

// @f4 0x1423e47e0  Scaleform/render/text/text_sgmlparser.h:956
// Scaleform::Render::Text::SGMLParser<wchar_t>::ParseFloat
// src: PDB 1.10.155

bool Scaleform_Render_Text_SGMLParser_wchar_t_ParseFloat(float* pdestVal, const wchar_t* pstr, size_t len)
{
    if (!len)
        return false;

    const wchar_t* p = pstr;
    const wchar_t* end;
    end = pstr + len;

    double frac = 0.0;
    double value = 0.0;
    double sign = 1.;

    if (*p == L'-')
    {
        sign = -1.;
        p += 1u;
    }
    else if (*p == L'+')
    {
        ++p;
    }

    while (p < end)
    {
        if ((unsigned short)(*p - 0x2c) & 0xfffd)
        {
            if (!isdigit((unsigned short)*p))
                return false;
            value = value * 10. + (double)(*p - L'0');
            p += 1;
        }
        else
            break;
    }

    if (p < end && (*p == L',' || *p == L'.'))
    {
        p += 1;
        while (p < end)
        {
            if (!isdigit((unsigned short)*p))
                return false;
            frac = (frac + (*p - L'0')) * 0.1;
            ++p;
        }
        value += frac;
    }

    *pdestVal = (float)(value * sign);
    return true;
}
