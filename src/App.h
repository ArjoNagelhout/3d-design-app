#ifndef APP_H
#define APP_H

#include <filesystem>
#include <list>
#include <memory>

#include "Document.h"

namespace app {
class App final {
 public:
  explicit App() = default;

  Document* NewDocument();

  Document* OpenDocument(const std::filesystem::path& path);

  bool CloseDocument(Document* document);

 private:
  std::list<Document> m_open_documents;
};
}  // namespace app

#endif  // APP_H
