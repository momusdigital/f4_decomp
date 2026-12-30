#include "f4_common.h"
#include "NiPoint3.h"

#include <fstream>

// Q14: Use the linked instantiation of the file stream destructor.
template <> std::basic_ofstream<char>::~basic_ofstream();
template <> __declspec(dllimport) std::basic_ios<char>::~basic_ios();

namespace NVFlex {

// src: PC_PDB_2019 0x14025eeb0
void ExportToObj(const char* path, NiPoint3* positions, unsigned int numPositions,
                 unsigned int* indices, unsigned int numIndices)
{
    std::ofstream file(path);
    // Q14: Use the stream library's out-of-line state check.
    const auto streamFailed = &std::ios_base::operator!;
    if ((file.*streamFailed)())
        return;

    std::ostream& positionHeader = file << "# positions";
    positionHeader << std::endl;
    for (unsigned int vertex = 0; vertex < numPositions; ++vertex) {
        const float x = positions[vertex].x;
        const float y = positions[vertex].y;
        const float z = positions[vertex].z;
        // Q14: Retain the stream insertion results between coordinates.
        std::ostream& xField = file << "v " << x;
        std::ostream& yField = xField << " " << y;
        std::ostream& zField = yField << " " << z;
        zField << std::endl;
    }

    std::ostream& faceHeader = file << "# faces";
    faceHeader << std::endl;
    const unsigned int numFaces = numIndices / 3;
    if (numFaces != 0) {
        size_t facesRemaining = numFaces;
        do {
            // Q14: Read the indices before the insertions and retain each insertion result.
            const unsigned int third = indices[2];
            const unsigned int second = indices[1];
            const unsigned int first = indices[0];

            std::ostream& facePrefix = file << "f ";
            std::ostream& firstField = facePrefix << first + 1;
            std::ostream& secondPrefix = firstField << " ";
            std::ostream& secondField = secondPrefix << second + 1;
            std::ostream& thirdPrefix = secondField << " ";
            std::ostream& thirdField = thirdPrefix << third + 1;
            thirdField << std::endl;
            indices += 3;
        } while (--facesRemaining != 0);
    }
}

} // namespace NVFlex
