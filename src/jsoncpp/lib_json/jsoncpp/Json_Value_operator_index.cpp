#include "f4_common.h"
#include <sstream>

class Json {
public:
    class Value {
    public:
        const Value& operator[](int index) const;
        const Value& operator[](unsigned int index) const;
    };
};

extern const char str_in_Json_Value_operator_int_index_const_i[];
extern const char str_src_lib_json_jsoncpp_cpp[];
extern const char str_false_oss_str_c_str[];

extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* expression, const wchar_t* file, unsigned int line);
extern "C" __declspec(dllimport) void __cdecl abort();

const Json::Value& Json::Value::operator[](int index) const
{
    if (index < 0) {
        std::ostringstream oss;
        oss << str_in_Json_Value_operator_int_index_const_i;
        _wassert((const wchar_t*)str_false_oss_str_c_str, (const wchar_t*)str_src_lib_json_jsoncpp_cpp, 0xd11);
        abort();
    }
    return (*this)[(unsigned int)index];
}
