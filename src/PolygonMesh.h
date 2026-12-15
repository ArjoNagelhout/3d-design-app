#ifndef POLYGONMESH_H
#define POLYGONMESH_H

#include <simd/simd.h>

#include <iostream>
#include <optional>

namespace app {
class PolygonMesh final {
 public:
  explicit PolygonMesh() = default;

  void Serialize(std::ostream& out);

  [[nodiscard]] static std::optional<PolygonMesh> Deserialize(std::istream& in);

 private:
  // for each vertex attribute, we create a separate array
  // (struct of arrays)
  std::vector<simd::float3> positions;
  std::vector<simd::float3> normals;
  std::vector<simd::float3> colors;
  std::vector<simd::float2> uvs;
  // additional attributes can be added later

  std::vector<unsigned int> indices;
  std::vector<unsigned int> faces_vertex_count;
};

[[nodiscard]] static PolygonMesh ImportObj(std::istream& in);

[[nodiscard]] static PolygonMesh ImportStl(std::istream& in);

[[nodiscard]] static PolygonMesh ImportPly(std::istream& in);
}  // namespace app

#endif  // POLYGONMESH_H
