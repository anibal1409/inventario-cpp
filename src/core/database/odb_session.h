#ifndef ODB_SESSION_H
#define ODB_SESSION_H

#include <memory>
#include <string>

namespace odb {
namespace mysql {
class database;
} // namespace mysql
} // namespace odb

class OdbSession {
public:
  static std::shared_ptr<odb::mysql::database> create(const std::string& user,
                                                      const std::string& password,
                                                      const std::string& database,
                                                      const std::string& host = "localhost",
                                                      unsigned int port = 3306);
};

#endif // ODB_SESSION_H
