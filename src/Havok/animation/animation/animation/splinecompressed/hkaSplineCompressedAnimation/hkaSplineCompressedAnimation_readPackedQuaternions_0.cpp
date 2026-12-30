#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaAnimation.h"


class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion32(const unsigned char* data, hkQuaternionf* out);
};


class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int TYPE> void readPackedQuaternions(const unsigned char* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
};

template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<0>(const unsigned char* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const
{
    const int size = 4;
    dataInOut = (const unsigned char*)(((unsigned __int64)dataInOut + (size - 1)) & ~(unsigned __int64)(size - 1));
    for (int i = 0; i <= p; i++)
        hkaSignedQuaternion::unpackSignedQuaternion32(dataInOut + (span - p + i) * size, &P[i]);
    dataInOut += size * (n + 1);
}
