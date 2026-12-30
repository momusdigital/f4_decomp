#include <vector>
#include <string>

namespace Json {
    // src: PC_PDB_2019 (class names); layout from jsoncpp's reader (public source)
    class Reader {
    public:
        struct StructuredError {
            ptrdiff_t offset_start;
            ptrdiff_t offset_limit;
            std::string message;
        };
    };
}

// src: PC_PDB_2019 0x14148e550
template void std::vector<Json::Reader::StructuredError>::_Reallocate(size_t);
