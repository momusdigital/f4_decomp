#include <map>
#include <cstdlib>

namespace Json {
enum ValueType { nullValue, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue };

class Value {
public:
    class CZString {
    public:
        enum DuplicationPolicy { noDuplication, duplicate, duplicateOnCopy };
        ~CZString() {
            if (cstr_ && storage_.policy_ == duplicate)
                std::free(const_cast<char*>(cstr_));
        }
        bool operator<(const CZString&) const;

    private:
        struct StringStorage {
            unsigned policy_ : 2;
            unsigned length_ : 30;
        };
        const char* cstr_;
        union {
            unsigned index_;
            StringStorage storage_;
        };
    };
    typedef std::map<CZString, Value> ObjectValues;
    ~Value();

private:
    union ValueHolder {
        __int64 int_;
        unsigned __int64 uint_;
        double real_;
        bool bool_;
        char* string_;
        ObjectValues* map_;
    } value_;
    ValueType type_ : 8;
    unsigned allocated_ : 1;
    struct CommentInfo;
    CommentInfo* comments_;
    size_t start_;
    size_t limit_;
};
}

typedef Json::Value::ObjectValues ObjectValues;
typedef ObjectValues::_Mybase ObjectTree;

// src: symbol map, JSON object tree iterator erase
template ObjectTree::iterator ObjectTree::erase(ObjectTree::const_iterator);
