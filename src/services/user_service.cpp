#include "services/user_service.h"

#include <memory>
#include <stdexcept>

#include <odb/query.hxx>
#include <odb/result.hxx>
#include <odb/transaction.hxx>

#include "user-odb.hxx"
#include "user_vm-odb.hxx"

/**
 * @brief Constructor que recibe la conexión ODB.
 *
 * @param database Instancia compartida de la base de datos MySQL manejada por ODB.
 * @throws std::invalid_argument si la conexión es nula.
 */
UserService::UserService(std::shared_ptr<odb::mysql::database> database)
  : database_(std::move(database)) {
  if (!database_) {
    throw std::invalid_argument("La instancia de base de datos no puede ser nula");
  }
}

/**
 * @brief Recupera todos los usuarios disponibles.
 */
std::vector<User> UserService::getUsers() {
  std::vector<User> users;
  odb::transaction transaction(database_->begin());
  odb::result<User> result(database_->query<User>());
  for (const User& user : result) {
    users.push_back(user);
  }
  transaction.commit();
  return users;
}

std::vector<UserVM> UserService::getUserViewModels() {
  std::vector<UserVM> viewModels;
  odb::transaction transaction(database_->begin());
  odb::result<UserListView> result(database_->query<UserListView>());
  for (const UserListView& row : result) {
    viewModels.emplace_back(UserViewModelMapper::map(row));
  }
  transaction.commit();
  return viewModels;
}

/**
 * @brief Busca un usuario por su identificador.
 */
std::optional<User> UserService::findById(unsigned long id) {
  odb::transaction transaction(database_->begin());
  std::optional<User> user;
  std::unique_ptr<User> ptr(database_->find<User>(id));
  if (ptr) {
    user = *ptr;
  }
  transaction.commit();
  return user;
}

/**
 * @brief Busca un usuario por su nombre de usuario.
 */
std::optional<User> UserService::findByUsername(const std::string& username) {
  typedef odb::query<User> Query;

  odb::transaction transaction(database_->begin());
  std::unique_ptr<User> result(database_->query_one<User>(Query::username == username));
  std::optional<User> user;
  if (result) {
    user = *result;
  }
  transaction.commit();
  return user;
}

/**
 * @brief Persiste un nuevo usuario.
 */
User UserService::createUser(const User& userData) {
  odb::transaction transaction(database_->begin());
  User copy(userData);
  database_->persist(copy);
  transaction.commit();
  return copy;
}

/**
 * @brief Actualiza un usuario existente.
 */
std::optional<User> UserService::updateUser(unsigned long id, const User& userData) {
  odb::transaction transaction(database_->begin());
  std::unique_ptr<User> existing(database_->find<User>(id));
  if (!existing) {
    transaction.rollback();
    return std::nullopt;
  }

  existing->setUsername(userData.getUsername());
  existing->setPassword(userData.getPassword());
  existing->setEmail(userData.getEmail());
  existing->setFirstName(userData.getFirstName());
  existing->setLastName(userData.getLastName());
  existing->setRole(userData.getRole());
  existing->setActive(userData.isActive());

  database_->update(*existing);
  User updated = *existing;
  transaction.commit();
  return updated;
}

/**
 * @brief Elimina un usuario por identificador.
 */
bool UserService::deleteUser(unsigned long id) {
  odb::transaction transaction(database_->begin());
  try {
    database_->erase<User>(id);
    transaction.commit();
    return true;
  } catch (const odb::object_not_persistent&) {
    transaction.rollback();
    return false;
  }
}
