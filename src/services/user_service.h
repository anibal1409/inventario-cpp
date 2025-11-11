#ifndef USER_SERVICE_H
#define USER_SERVICE_H

#include <optional>
#include <vector>

#include <odb/mysql/database.hxx>

#include "models/user.h"
#include "viewmodels/user_vm.h"

/**
 * @brief Servicio de dominio para gestionar usuarios mediante ODB.
 *
 * Encapsula las operaciones CRUD básicas sobre la entidad `User` usando
 * transacciones y consultas del ORM.
 */
class UserService {
public:
  /**
   * @brief Construye el servicio con una instancia de base de datos ODB.
   * @param database Conexión MySQL administrada por ODB. No debe ser nula.
   * @throws std::invalid_argument si la conexión es nula.
   */
  explicit UserService(std::shared_ptr<odb::mysql::database> database);

  /**
   * @brief Obtiene todos los usuarios almacenados en la base de datos.
   * @return Vector de usuarios.
   */
  std::vector<User> getUsers();
  std::vector<UserVM> getUserViewModels();

  /**
   * @brief Busca un usuario por su identificador primario.
   * @param id Identificador del usuario.
   * @return Usuario si existe; std::nullopt en caso contrario.
   */
  std::optional<User> findById(unsigned long id);

  /**
   * @brief Busca un usuario por su nombre de usuario.
   * @param username Nombre de usuario único.
   * @return Usuario si existe; std::nullopt en caso contrario.
   */
  std::optional<User> findByUsername(const std::string& username);

  /**
   * @brief Crea un nuevo usuario en la base de datos.
   * @param userData Datos del usuario a crear (debe incluir valores válidos).
   * @return Usuario persistido con su ID generado.
   */
  User createUser(const User& userData);

  /**
   * @brief Actualiza los datos de un usuario existente.
   * @param id Identificador del usuario a actualizar.
   * @param userData Valores a persistir (sobrescriben los actuales).
   * @return Usuario actualizado si existe; std::nullopt si no se encontró.
   */
  std::optional<User> updateUser(unsigned long id, const User& userData);

  /**
   * @brief Elimina un usuario por su identificador.
   * @param id Identificador del usuario.
   * @return true si se eliminó; false si no existía.
   */
  bool deleteUser(unsigned long id);

private:
  std::shared_ptr<odb::mysql::database> database_;
};

#endif // USER_SERVICE_H
