#include "f4_common.h"

// src: PC_PDB_2019 0x1421bff10
namespace Scaleform {

class MsgFormat
{
public:
    class Sink
    {
    public:
        int Type;
        void* SinkData[2];
    };
    MsgFormat(const Sink& r);
    virtual ~MsgFormat();
    void Parse(const char* fmt);
    void FinishFormatD();
    template <typename T> void FormatD1(const T& v);
    unsigned __int64 GetStrSize() const { return StrSize; }

    void* pad0;
    unsigned __int64 StrSize;
    char pad[0x3e8];
};

template <typename T1>
unsigned __int64 Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1)
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}

template unsigned __int64 Format<unsigned int>(const MsgFormat::Sink& result, const char* fmt, const unsigned int& v1);

}
