#include "f4_common.h"

struct StringTable;

namespace bnet {

enum LoggerSeverity { kSeverityError = 4 };
class BdkMemoryLogT;

class Logger {
public:
    template <class T> static void Log(LoggerSeverity severity, const char* format, ...);
};

namespace _impl {
template <class T> class StdAllocator;
namespace _detail {

template <class C, int Capacity, int Flag0, int Flag1, class Alloc>
class FixedString {
public:
    void Reset() { length = 0; text[0] = 0; }
    void* unknown00;
    size_t length;
    C text[Capacity];
    char pad[0x120];
private:
    void Append(const C* str, size_t n);
    friend struct ::StringTable;
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];

const char* bnet_EndpointRootPath(unsigned int index, unsigned char flag);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* s);

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char> > NameString;

struct StringTable {
    char pad[0x110];
    NameString names[20];

    void bnet_ServerInfo_SetAllRootPaths(unsigned char flag);
};

void StringTable::bnet_ServerInfo_SetAllRootPaths(unsigned char flag)
{
    for (size_t i = 0; i < 20; ++i)
    {
        const char* s = bnet_EndpointRootPath((unsigned int)i, flag);
        names[i].Reset();
        if (!s)
        {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kSeverityError, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        else
            names[i].Append(s, bnet_impl_StringUtil_CodePointLength_char(s));
    }
}
