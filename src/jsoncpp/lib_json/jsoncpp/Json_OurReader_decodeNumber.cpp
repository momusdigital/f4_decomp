#include "f4_common.h"
#include <deque>
#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// JsonCpp 1.6.2, amalgamated into jsoncpp.cpp: the parts this function and its callees use.
namespace Json
{
    typedef char Char;

    enum ValueType
    {
        nullValue = 0,
        intValue,
        uintValue,
        realValue,
        stringValue,
        booleanValue,
        arrayValue,
        objectValue
    };

    static inline void releaseStringValue(char* value) { free(value); }

    class Value
    {
    public:
        class CommentInfo
        {
        public:
            CommentInfo();
            ~CommentInfo();

            char* comment_;
        };

        class ObjectValues
        {
        public:
            ObjectValues();
            ~ObjectValues();
        };

        Value(ValueType type = nullValue)
        {
            initBasic(type);
            switch (type)
            {
            case nullValue:
                break;
            case intValue:
            case uintValue:
                value_.int_ = 0;
                break;
            case realValue:
                value_.real_ = 0.0;
                break;
            case stringValue:
                value_.string_ = 0;
                break;
            case arrayValue:
            case objectValue:
                value_.map_ = new ObjectValues();
                break;
            case booleanValue:
                value_.bool_ = false;
                break;
            default:
                assert(false);
            }
        }

        typedef unsigned int UInt;
        typedef __int64 LargestInt;
        typedef unsigned __int64 LargestUInt;

        static const LargestInt minLargestInt = LargestInt(~(LargestUInt(-1) / 2));
        static const LargestUInt maxLargestUInt = LargestUInt(-1);
        static const int maxInt = int(UInt(-1) / 2);

        Value(LargestInt value)
        {
            initBasic(intValue);
            value_.int_ = value;
        }

        Value(LargestUInt value)
        {
            initBasic(uintValue);
            value_.uint_ = value;
        }

        Value(double value)
        {
            initBasic(realValue);
            value_.real_ = value;
        }

        ~Value()
        {
            switch (type_)
            {
            case nullValue:
            case intValue:
            case uintValue:
            case realValue:
            case booleanValue:
                break;
            case stringValue:
                if (allocated_)
                    releaseStringValue(value_.string_);
                break;
            case arrayValue:
            case objectValue:
                delete value_.map_;
                break;
            default:
                assert(false);
            }

            if (comments_)
                delete[] comments_;
        }

        Value& operator=(Value other)
        {
            swap(other);
            return *this;
        }

        void swap(Value& other)
        {
            swapPayload(other);
            std::swap(comments_, other.comments_);
            std::swap(start_, other.start_);
            std::swap(limit_, other.limit_);
        }

        void swapPayload(Value& other)
        {
            ValueType temp = type_;
            type_ = other.type_;
            other.type_ = temp;
            std::swap(value_, other.value_);
            int temp2 = allocated_;
            allocated_ = other.allocated_;
            other.allocated_ = temp2 & 0x1;
        }

        void setOffsetStart(ptrdiff_t start) { start_ = start; }
        void setOffsetLimit(ptrdiff_t limit) { limit_ = limit; }

    private:
        void initBasic(ValueType type, bool allocated = false)
        {
            type_ = type;
            allocated_ = allocated;
            comments_ = 0;
            start_ = 0;
            limit_ = 0;
        }

        union ValueHolder
        {
            __int64 int_;
            unsigned __int64 uint_;
            double real_;
            bool bool_;
            char* string_;
            ObjectValues* map_;
        } value_;
        ValueType type_ : 8;
        unsigned int allocated_ : 1;
        CommentInfo* comments_;
        ptrdiff_t start_;
        ptrdiff_t limit_;
    };

    // std::stack<Value*> over std::deque<Value*>. The deque's end() was folded with an
    // identical instantiation, so it is reached through its address placeholder.
    class ValueStack : public std::deque<Value*>
    {
    public:
        iterator std_deque_Json_Value_std_allocator_Json_Value_end();

        Value*& top() { return *(std_deque_Json_Value_std_allocator_Json_Value_end() - 1); }
    };

    class OurReader
    {
    public:
        typedef const Char* Location;

        class Token
        {
        public:
            int type_;
            Location start_;
            Location end_;
        };

        class ErrorInfo
        {
        public:
            Token token_;
            std::string message_;
            Location extra_;
        };

    private:
        bool decodeDouble(Token& token);

        bool decodeDouble(Token& token, Value& decoded)
        {
            double value = 0;
            const int bufferSize = 32;
            int count;
            ptrdiff_t const length = token.end_ - token.start_;

            // Sanity check to avoid buffer overflow exploits.
            if (length < 0)
            {
                return addError("Unable to parse token length", token);
            }
            size_t const ulength = static_cast<size_t>(length);

            // Avoid using a string constant for the format control string given to sscanf.
            char format[] = "%lf";

            if (length <= bufferSize)
            {
                Char buffer[bufferSize + 1];
                memcpy(buffer, token.start_, ulength);
                buffer[length] = 0;
                count = sscanf(buffer, format, &value);
            }
            else
            {
                std::string buffer(token.start_, token.end_);
                count = sscanf(buffer.c_str(), format, &value);
            }

            if (count != 1)
                return addError("'" + std::string(token.start_, token.end_) + "' is not a number.", token);
            decoded = value;
            return true;
        }

        bool decodeNumber(Token& token);

        bool decodeNumber(Token& token, Value& decoded)
        {
            // Attempts to parse the number as an integer. If the number is
            // larger than the maximum supported value of an integer then
            // we decode the number as a double.
            Location current = token.start_;
            bool isNegative = *current == '-';
            if (isNegative)
                ++current;
            Value::LargestUInt maxIntegerValue =
                isNegative ? Value::LargestUInt(-Value::minLargestInt) : Value::maxLargestUInt;
            Value::LargestUInt threshold = maxIntegerValue / 10;
            Value::LargestUInt value = 0;
            while (current < token.end_)
            {
                Char c = *current++;
                if (c < '0' || c > '9')
                    return decodeDouble(token, decoded);
                Value::UInt digit(c - '0');
                if (value >= threshold)
                {
                    // We've hit or exceeded the max value divided by 10 (rounded down). If
                    // a) we've only just touched the limit, b) this is the last digit, and
                    // c) it's small enough to fit in that rounding delta, we're okay.
                    // Otherwise treat this number as a double to avoid overflow.
                    if (value > threshold || current != token.end_ || digit > maxIntegerValue % 10)
                    {
                        return decodeDouble(token, decoded);
                    }
                }
                value = value * 10 + digit;
            }
            if (isNegative)
                decoded = -Value::LargestInt(value);
            else if (value <= Value::LargestUInt(Value::maxInt))
                decoded = Value::LargestInt(value);
            else
                decoded = value;
            return true;
        }

        bool addError(const std::string& message, Token& token, Location extra = 0);

        Value& currentValue() { return *(nodes_.top()); }

        ValueStack nodes_;
        std::deque<ErrorInfo> errors_;
        std::string document_;
        Location begin_;
        Location end_;
    };

    // src: PC_PDB_2019 0x141492a20
    bool OurReader::decodeNumber(Token& token)
    {
        Value decoded;
        if (!decodeNumber(token, decoded))
            return false;
        currentValue().swapPayload(decoded);
        currentValue().setOffsetStart(token.start_ - begin_);
        currentValue().setOffsetLimit(token.end_ - begin_);
        return true;
    }
}
