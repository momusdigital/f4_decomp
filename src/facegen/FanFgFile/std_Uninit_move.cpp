#include "f4_common.h"
#include <vector>

// FaceGen matrix (field names guessed; only its 0x20 size is used here): rows, columns and the element storage.
template <class T>
class FR2MatrixVTC
{
public:
    FR2MatrixVTC(const FR2MatrixVTC& rhs);
    ~FR2MatrixVTC();

    unsigned int nrows;
    unsigned int ncols;
    std::vector<T> m_data;
};

struct FanFgResidualS
{
    float resOffset;
    float resScale;
    FR2MatrixVTC<float> resMode[4];
};

// src: PC_PDB_2019 0x1429326a0
// Moves residuals into raw storage, one copy construction each.
namespace std
{
template <>
FanFgResidualS* _Uninit_move<FanFgResidualS*, FanFgResidualS*, allocator<FanFgResidualS>, FanFgResidualS>(
    FanFgResidualS* _First, FanFgResidualS* _Last, FanFgResidualS* _Dest,
    _Wrap_alloc<allocator<FanFgResidualS> >& _Al, FanFgResidualS*, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, (FanFgResidualS&&)*_First);
    return _Dest;
}
}
