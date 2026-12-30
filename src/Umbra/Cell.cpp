// Functions of Umbra/Cell in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x142905930
namespace Umbra {

// Cell: a reference to one cell of a tome (-1 fields mean "none").
class Cell {
public:
    bool valid() const;  // src: modding community (Buffout 4 PDB)

private:
    int tomeIndex;
    int cellIndex;
};

// Tells whether the cell refers to a real tome and cell.
bool Cell::valid() const
{
    return tomeIndex != -1 && cellIndex != -1;
}

}  // namespace Umbra
