#include "app.h"

namespace app {
Document* App::OpenDocument(const std::filesystem::path& path) {
  if (!std::filesystem::exists(path)) {
    return nullptr;
  }

  return nullptr;
}

bool App::CloseDocument(Document* document) {
  return false;
}
}  // namespace app