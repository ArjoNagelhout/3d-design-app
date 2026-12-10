#include "PolygonMesh.h"

namespace app {

constexpr static std::string_view kIdentifier = "3d-design-app:PolygonMesh";

void PolygonMesh::Serialize(std::ostream& out) {
  // write identifier
  out << kIdentifier << ';';

  // write version
  out << "v1" << ';';

  // write vertex count
  
}

PolygonMesh PolygonMesh::Deserialize(std::istream& in) {
  return PolygonMesh();
}
}  // namespace app