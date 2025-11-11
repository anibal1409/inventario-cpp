#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <memory>
#include <string>

namespace odb {
namespace mysql {
class database;
} // namespace mysql
} // namespace odb

class DatabaseManager {
public:
  DatabaseManager();
  ~DatabaseManager();

  bool openConnection(const std::string& host, const std::string& user, const std::string& password,
                      const std::string& database, unsigned int port = 3306);

  void closeConnection();

  bool isConnected() const;
  const std::string& getLastError() const;
  std::shared_ptr<odb::mysql::database> getDatabase() const;

private:
  std::shared_ptr<odb::mysql::database> database_;
  std::string lastError_;
  bool isConnected_;
};

#endif // DATABASE_MANAGER_H
