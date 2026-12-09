#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <filesystem>
#include <list>
#include <string>
#include <string_view>

#include "Image.h"
#include "PolygonMesh.h"
#include "Scene.h"

namespace app {
class Document final {
 public:
  explicit Document() = default;

  // returns std::nullopt if the document has not been saved yet to disk
  [[nodiscard]] const std::optional<std::filesystem::path>& FilePath() const;

  [[nodiscard]] std::string_view Name() const;

  void Save();

  void SaveAs(const std::filesystem::path& path);

  void Undo();

  void Redo();

 private:
  std::optional<std::filesystem::path> m_file_path;
  std::string m_name;

  // data:
  std::list<Scene> m_scenes;
  std::list<PolygonMesh> m_polygon_meshes;
  std::list<Image> m_images;
};
}  // namespace app

#endif  // DOCUMENT_H
