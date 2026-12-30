#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Date;
}
}
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Date {
public:
    static int MonthFromTime(double time);
    static int MonthFromYearDay(int, int);
    static double YearFromTime(double);
};
}
}
}
}
}

// src: PC_PDB_2019 0x142199200
int Scaleform::GFx::AS3::Instances::fl::Date::MonthFromTime(double time)
{
    int v1;
    double v2;
    double v3;
    double v4;
    double v5;
    double v6;

    v2 = ::Scaleform::GFx::AS3::Instances::fl::Date::YearFromTime(time);
    v3 = (double)floor(time / 86400000.0);
    v4 = (double)floor((v2 - 1969.0) * 0.25);
    v5 = (double)floor((v2 - 1901.0) / 100.0);
    v6 = (double)floor((v2 - 1601.0) / 400.0);
    v1 = ::Scaleform::GFx::AS3::Instances::fl::Date::MonthFromYearDay((int)v2, (int)(v3 - (((v4 + (v2 - 1970.0) * 365.0) - v5) + v6)));
    return v1;
}
