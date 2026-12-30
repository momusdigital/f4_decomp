// Functions of jsoncpp/lib_json/jsoncpp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string>
#include <vector>
#include <ostream>

// @f4 0x1414a58e0  jsoncpp/src/lib_json/jsoncpp.cpp:4951
// src: PC_PDB_2019 0x1414a58e0
// src: jsoncpp 1.6.2 src/lib_json/json_writer.cpp (BuiltStyledStreamWriter::writeWithIndent)

namespace Json {
class StreamWriter {
public:
  virtual ~StreamWriter();
protected:
  std::ostream* sout_;
};
class BuiltStyledStreamWriter : public StreamWriter {
public:
  void writeWithIndent(std::string const& value);
private:
  void writeIndent() {
    if (!indentation_.empty()) {
      *sout_ << '\n' << indentString_;
    }
  }
  std::vector<std::string> childValues_;
  std::string indentString_;
  int rightMargin_;
  std::string indentation_;
  int cs_;
  std::string colonSymbol_;
  std::string nullSymbol_;
  std::string endingLineFeedSymbol_;
  bool addChildValues_ : 1;
  bool indented_ : 1;
};

void BuiltStyledStreamWriter::writeWithIndent(std::string const& value) {
  if (!indented_) writeIndent();
  *sout_ << value;
  indented_ = false;
}
}

// @f4 0x1414a5940  jsoncpp/src/lib_json/jsoncpp.cpp:4671
namespace ns_Json_StyledStreamWriter_writeWithIndent {
// jsoncpp's styled stream writer.  src: PC_PDB_2019 0x1414a5940
class StyledStreamWriter {
public:
    void writeWithIndent(const std::string& value);

    std::vector<std::string> childValues_;   // +0x00
    std::ostream* document_;                 // +0x18
    std::string indentString_;               // +0x20
    unsigned int rightMargin_;               // +0x40
    std::string indentation_;                // +0x48
    bool addChildValues_ : 1;                // +0x68 bit 0
    bool indented_ : 1;                      // +0x68 bit 1
};

// Writes one value, indenting it first when a new line is needed.
void StyledStreamWriter::writeWithIndent(const std::string& value)
{
    if (!indented_)
        *document_ << '\n' << indentString_;

    *document_ << value;
    indented_ = false;
}
}   // namespace ns_Json_StyledStreamWriter_writeWithIndent

// @f4 0x1414a59a0  jsoncpp/src/lib_json/jsoncpp.cpp:4461
struct Owner_1414a59a0
{
    char pad00[0x20];
    char text[0x20];    // 0x20
};

void Json_StyledWriter_writeIndent(Owner_1414a59a0* owner, const char* value);
void std_basic_string_char_std_char_traits_char_std_allocator_char_append_basic_string(void* text, const char* value, size_t pos, size_t count);

void Json_StyledWriter_writeWithIndent(Owner_1414a59a0* owner, const char* value)
{
    Json_StyledWriter_writeIndent(owner, value);
    std_basic_string_char_std_char_traits_char_std_allocator_char_append_basic_string(owner->text, value, 0, (size_t)-1);
}
