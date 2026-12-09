#include "App.h"

namespace app {
Document* App::NewDocument() {
  Document* document = &m_open_documents.emplace_back();
  return document;
}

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