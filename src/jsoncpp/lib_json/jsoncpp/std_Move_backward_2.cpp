#include "f4_common.h"
#include <string>
#include <deque>

namespace Json {
class OurReader {
public:
    typedef char Char;
    typedef const Char* Location;
    enum TokenType { tokenEndOfStream=0, tokenObjectBegin, tokenObjectEnd, tokenArrayBegin, tokenArrayEnd, tokenString, tokenNumber, tokenTrue, tokenFalse, tokenNull, tokenNaN, tokenPosInf, tokenNegInf, tokenArraySeparator, tokenMemberSeparator, tokenComment, tokenError };
    class Token { public: TokenType type_; Location start_; Location end_; };
    class ErrorInfo { public: Token token_; std::string message_; Location extra_; };
};
}

// src: PC_PDB_2019 0x141484ca0
extern "C" Json::OurReader::ErrorInfo& std_Deque_iterator_operator_mul_OurReader(void*);
typedef std::_Deque_val<std::_Deque_simple_types<Json::OurReader::ErrorInfo> > ErrorDequeVal;
template<> Json::OurReader::ErrorInfo& std::_Deque_iterator<ErrorDequeVal>::operator*() const {
    return std_Deque_iterator_operator_mul_OurReader((void*)this);
}
typedef std::_Deque_iterator<ErrorDequeVal> ErrorIterator;
template ErrorIterator std::_Move_backward<ErrorIterator, ErrorIterator>(
    ErrorIterator, ErrorIterator, ErrorIterator, std::_Nonscalar_ptr_iterator_tag);
