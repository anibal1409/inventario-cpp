#include "core/database/odb_session.h"

#include <odb/mysql/database.hxx>

std::shared_ptr<odb::mysql::database> OdbSession::create(const std::string& user,
                                                         const std::string& password,
                                                         const std::string& database,
                                                         const std::string& host,
                                                         unsigned int port) {
  return std::make_shared<odb::mysql::database>(user, password, database, host, port);
}
