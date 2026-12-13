#include "PolygonMesh.h"

namespace app {

constexpr static std::string_view kIdentifier = "3d-design-app:PolygonMesh";

template <typename T>
static void WriteAsBytes(std::ostream& out, const T& value) {
  out.write(reinterpret_cast<const char*>(&value), sizeof(T));
}

template <>
void WriteAsBytes<simd::float3>(std::ostream& out, const simd::float3& value) {
  WriteAsBytes<float>(out, value.x);
  WriteAsBytes<float>(out, value.y);
  WriteAsBytes<float>(out, value.z);
}

template <typename T>
static void WriteAsBytes(std::ostream& out, const std::vector<T>& value) {
  // first write the size of the vector
  WriteAsBytes(out, value.size());

  // then write the individual elements
  for (const T& v : value) {
    WriteAsBytes(out, v);
  }
}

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