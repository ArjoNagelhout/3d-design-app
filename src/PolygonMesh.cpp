#include "PolygonMesh.h"

#include "Serialization.h"

namespace app {

constexpr static std::string_view kPolygonMeshIdentifier = "3d-design-app:PolygonMesh";

void PolygonMesh::Serialize(std::ostream& out) {
  // write identifier
  out << kPolygonMeshIdentifier << ';';

  // write version
  out << "v1" << ';';

  // write fields
  WriteField(out, "positions", positions);
  WriteField(out, "normals", normals);
  WriteField(out, "colors", colors);
  WriteField(out, "uvs", uvs);
  WriteField(out, "indices", indices);
  WriteField(out, "faces_vertex_count", faces_vertex_count);
}

std::optional<PolygonMesh> PolygonMesh::Deserialize(std::istream& in) {
  // read identifier
  {
    std::string identifier;
    std::getline(in, identifier, ';');

    if (identifier != kPolygonMeshIdentifier) {
      return std::nullopt;  // not a polygon mesh
    }
  }

  // read version
  {
    std::string version;
    std::getline(in, version, ';');

    if (version != "v1") {
      return std::nullopt;  // we only know how to parse v1
    }
  }

  // read fields
  PolygonMesh out;
  if (!ReadField(in, "positions", out.positions) ||
      !ReadField(in, "normals", out.normals) ||
      !ReadField(in, "colors", out.colors) ||
      !ReadField(in, "uvs", out.uvs) ||
      !ReadField(in, "indices", out.indices) ||
      !ReadField(in, "faces_vertex_count", out.faces_vertex_count)) {
    return std::nullopt;
  }
  return out;
}
}  // namespace app