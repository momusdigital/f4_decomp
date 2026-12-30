#include "f4_common.h"
#include <vector>
namespace Json {
// A step of a JSON path.  src: modding community (Buffout 4 PDB)
class PathArgument;
}
// std::vector<Json::PathArgument*>::_Umove<Json::PathArgument**>  // src: modding community (Buffout 4 PDB)
template Json::PathArgument** std::vector<Json::PathArgument*>::_Umove<Json::PathArgument**>(Json::PathArgument**, Json::PathArgument**, Json::PathArgument**);
