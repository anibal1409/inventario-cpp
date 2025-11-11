#include "core/database/database_manager.h"

#include <odb/exceptions.hxx>
#include <odb/mysql/database.hxx>
#include <odb/schema-catalog.hxx>
#include <odb/transaction.hxx>

#include "producto-odb.hxx"
#include "user-odb.hxx"

DatabaseManager::DatabaseManager() : database_(nullptr), isConnected_(false) {}

DatabaseManager::~DatabaseManager() {
  closeConnection();
}

bool DatabaseManager::openConnection(const std::string& host, const std::string& user,
                                     const std::string& password, const std::string& databaseName,
                                     unsigned int port) {
  try {
    auto database =
      std::make_shared<odb::mysql::database>(user, password, databaseName, host, port);

    odb::transaction transaction(database->begin());
    transaction.commit();

    database_ = std::move(database);
    isConnected_ = true;
    lastError_.clear();

    try {
      odb::schema_catalog::create_schema(*database_, "", false);
    } catch (const odb::exception&) {
      // Es posible que el esquema ya exista; ignoramos la excepción.
    }

    return true;
  } catch (const odb::exception& ex) {
    lastError_ = ex.what();
  } catch (const std::exception& ex) {
    lastError_ = ex.what();
  }

  database_.reset();
  isConnected_ = false;
  return false;
}

void DatabaseManager::closeConnection() {
  database_.reset();
  isConnected_ = false;
}

bool DatabaseManager::isConnected() const {
  return isConnected_;
}

const std::string& DatabaseManager::getLastError() const {
  return lastError_;
}

std::shared_ptr<odb::mysql::database> DatabaseManager::getDatabase() const {
  return database_;
}
