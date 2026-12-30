// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string>
#include <sstream>
#include <memory>

// @f4 0x1414a3c60  jsoncpp/src/lib_json/jsoncpp.cpp:4939
namespace ns_Json_BuiltStyledStreamWriter_writeIndent {
struct Sub28 {
    void* data;
};

struct BuiltStyledStreamWriter {
    void* field0;
    void* sout_;
    void* childValues___Myfirst;
    void* childValues___Mylast;
    void* childValues___Myend;
    Sub28 indentString_;
    void* field30;
    void* indentString___Mysize;
    void* indentString___Myres;
    void* field48;
    void* indentation___Bx__Ptr;
    void* field58;
    void* indentation___Mysize;
    void writeIndent();
};

extern "C" void* std_operator_cast_std_char_traits_char_jsoncpp(void* p, char c);
extern "C" void std_operator_cast_char_std_char_traits_char_std_allocator_char(void* p, void* sub);

// Runs the second-stage handler on the embedded subobject when the object is active.
void BuiltStyledStreamWriter::writeIndent()
{
    if (indentation___Mysize)
        std_operator_cast_char_std_char_traits_char_std_allocator_char(std_operator_cast_std_char_traits_char_jsoncpp(sout_, 10), &indentString_);
}
}   // namespace ns_Json_BuiltStyledStreamWriter_writeIndent

// @f4 0x1414a3ca0  jsoncpp/src/lib_json/jsoncpp.cpp:4663
namespace ns_Json_StyledStreamWriter_writeIndent {
// The object this call forwards from; the destination slot sits at +0x20.
struct StyledStreamWriter
{
    unsigned char pad18[0x18];
    void* document_;            // 0x18
    void* indentString___Bx__Ptr;            // 0x20
};

extern "C" void* std_operator_cast_std_char_traits_char_jsoncpp(void* source, uint8_t kind);
extern "C" void std_operator_cast_char_std_char_traits_char_std_allocator_char(void* value, void* out);

// Looks the source value up, then hands it to the builder together with the
// destination slot.
extern "C" void Json_StyledStreamWriter_writeIndent(StyledStreamWriter* self)
{
    std_operator_cast_char_std_char_traits_char_std_allocator_char(std_operator_cast_std_char_traits_char_jsoncpp(self->document_, 0xa), &self->indentString___Bx__Ptr);
}
}   // namespace ns_Json_StyledStreamWriter_writeIndent

// @f4 0x1414a3cd0  jsoncpp/src/lib_json/jsoncpp.cpp:4450
namespace ns_Json_StyledWriter_writeIndent {
// src: PC_PDB_2019 0x1414a3cd0
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (StyledWriter::writeIndent)

namespace Json {
class StyledWriter {
public:
  void writeIndent();
private:
  char unused_[0x20];
  std::string document_;
  std::string indentString_;
};

void StyledWriter::writeIndent() {
  if (!document_.empty()) {
    char last = document_[document_.length() - 1];
    if (last == ' ')
      return;
    if (last != '\n')
      document_ += '\n';
  }
  document_ += indentString_;
}
}
}   // namespace ns_Json_StyledWriter_writeIndent

// @f4 0x1414a3dd0  jsoncpp/src/lib_json/jsoncpp.cpp:5088
namespace ns_Json_writeString {
namespace Json {

class Value;

class StreamWriter {
public:
  virtual ~StreamWriter();
  virtual int write(Value const& root, std::ostream& sout) = 0;

  class Factory {
  public:
    virtual ~Factory();
    virtual StreamWriter* newStreamWriter() const = 0;
  };
};

typedef std::auto_ptr<StreamWriter> StreamWriterPtr;

// src: PC_PDB_2019 0x1414a3dd0
std::string writeString(StreamWriter::Factory const& builder, Value const& root) {
  std::ostringstream sout;
  StreamWriterPtr writer(builder.newStreamWriter());
  writer->write(root, sout);
  return sout.str();
}

} // namespace Json
}   // namespace ns_Json_writeString
