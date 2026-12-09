#include "document.h"

namespace app {
const std::optional<std::filesystem::path>& Document::FilePath() const {
  return m_file_path;
}

[[nodiscard]] std::string_view Document::Name() const {
  return m_name;
}

void Document::Save() {}

void Document::SaveAs(const std::filesystem::path& path) {}

void Document::Undo() {}

void Document::Redo() {}
}  // namespace app