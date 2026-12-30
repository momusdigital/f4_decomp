// src: PC_PDB_2019 0x1421a6530
#include "f4_common.h"

extern "C" double __cdecl log(double v);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Classes
{
namespace fl
{

class Math
{
public:
    void log(double& result, double v);
};

void Math::log(double& result, double x)
{
    result = ::log(x);
}

} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
