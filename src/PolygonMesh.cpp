#include "PolygonMesh.h"

#include "Serialization.h"

namespace app {

constexpr static std::string_view kIdentifier = "3d-design-app:PolygonMesh";

void PolygonMesh::Serialize(std::ostream& out) {
  // write identifier
  out << kIdentifier << ';';

  // write version
  out << "v1" << ';';

  // write vertex buffers
  out << "positions;";
  WriteAsBytes(out, positions);

  out << "normals;";
  WriteAsBytes(out, normals);

  out << "colors;";
  WriteAsBytes(out, colors);

  out << "uvs;";
  WriteAsBytes(out, uvs);

  // write index and face buffers
  out << "indices;";
  WriteAsBytes(out, indices);

  out << "faces_vertex_count;";
  WriteAsBytes(out, faces_vertex_count);
}

PolygonMesh PolygonMesh::Deserialize(std::istream& in) {
  // parse identifier

  return PolygonMesh();
}
}  // namespace app