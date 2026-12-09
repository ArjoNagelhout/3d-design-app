#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <filesystem>
#include <string>
#include <string_view>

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
};
}  // namespace app

#endif  // DOCUMENT_H
