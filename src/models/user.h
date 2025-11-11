#ifndef USER_H
#define USER_H

#include <chrono>
#include <odb/core.hxx>
#include <odb/mysql/traits/chrono.hxx>
#include <string>

/**
 * @brief Entidad persistente que representa a un usuario del sistema de inventario.
 *
 * Mapea la tabla `users` descrita en `database_schema_mysql.sql`, incluyendo
 * credenciales, datos personales, rol y metadatos de auditoría.
 */
#pragma db object
class User {
public:
  /**
   * @brief Constructor por defecto requerido por ODB.
   */
  User() = default;

  /**
   * @brief Crea una instancia en memoria con los datos principales de un usuario.
   *
   * @param username Nombre de usuario único para autenticación.
   * @param password Contraseña (idealmente ya encriptada).
   * @param email Correo electrónico único.
   * @param firstName Nombre del usuario.
   * @param lastName Apellido del usuario.
   * @param role Rol dentro del sistema (`admin`, `manager` o `salesperson`).
   * @param isActive Indica si el usuario está habilitado para iniciar sesión.
   */
  User(const std::string& username, const std::string& password, const std::string& email,
       const std::string& firstName, const std::string& lastName,
       const std::string& role = "salesperson", bool isActive = true);

  /**
   * @brief Obtiene el identificador único generado por la base de datos.
   */
  unsigned long getId() const;

  /**
   * @brief Obtiene el nombre de usuario.
   */
  const std::string& getUsername() const;
  /**
   * @brief Actualiza el nombre de usuario.
   */
  void setUsername(const std::string& username);

  /**
   * @brief Obtiene la contraseña almacenada (hash).
   */
  const std::string& getPassword() const;
  /**
   * @brief Actualiza la contraseña (hash).
   */
  void setPassword(const std::string& password);

  /**
   * @brief Obtiene el correo electrónico del usuario.
   */
  const std::string& getEmail() const;
  /**
   * @brief Actualiza el correo electrónico.
   */
  void setEmail(const std::string& email);

  /**
   * @brief Obtiene el nombre propio del usuario.
   */
  const std::string& getFirstName() const;
  /**
   * @brief Actualiza el nombre propio.
   */
  void setFirstName(const std::string& firstName);

  /**
   * @brief Obtiene el apellido del usuario.
   */
  const std::string& getLastName() const;
  /**
   * @brief Actualiza el apellido del usuario.
   */
  void setLastName(const std::string& lastName);

  /**
   * @brief Obtiene el rol actual asignado.
   */
  const std::string& getRole() const;
  /**
   * @brief Establece el rol del usuario.
   */
  void setRole(const std::string& role);

  /**
   * @brief Indica si el usuario está activo.
   */
  bool isActive() const;
  /**
   * @brief Cambia el estado de activación.
   */
  void setActive(bool active);

  /**
   * @brief Devuelve la fecha de creación del registro.
   */
  std::chrono::system_clock::time_point getCreatedAt() const;
  /**
   * @brief Devuelve la fecha de última actualización.
   */
  std::chrono::system_clock::time_point getUpdatedAt() const;

private:
  friend class odb::access;

#pragma db id auto
  unsigned long id_{0};

#pragma db column("username") not_null unique
  /**
   * @brief Nombre de usuario único (login).
   */
  std::string username_;

#pragma db column("password") not_null
  /**
   * @brief Contraseña encriptada (hash).
   */
  std::string password_;

#pragma db column("email") not_null unique
  /**
   * @brief Correo electrónico único.
   */
  std::string email_;

#pragma db column("first_name") not_null
  /**
   * @brief Nombre de pila.
   */
  std::string firstName_;

#pragma db column("last_name") not_null
  /**
   * @brief Apellido del usuario.
   */
  std::string lastName_;

#pragma db column("role") type("ENUM('admin','manager','salesperson')")                            \
  not_null default("salesperson")
  /**
   * @brief Rol asignado en el sistema.
   */
  std::string role_{"salesperson"};

#pragma db column("is_active") not_null default(true)
  /**
   * @brief Bandera que indica si el usuario puede iniciar sesión.
   */
  bool isActive_{true};

#pragma db column("created_at") default("CURRENT_TIMESTAMP") type("TIMESTAMP") read_only
  /**
   * @brief Marca temporal de creación (administrada por la base de datos).
   */
  std::chrono::system_clock::time_point createdAt_;

#pragma db column("updated_at") default("CURRENT_TIMESTAMP") type("TIMESTAMP")                     \
  on_update("CURRENT_TIMESTAMP") read_only
  /**
   * @brief Marca temporal de la última modificación (administrada por la base de datos).
   */
  std::chrono::system_clock::time_point updatedAt_;
};

inline User::User(const std::string& username, const std::string& password,
                  const std::string& email, const std::string& firstName,
                  const std::string& lastName, const std::string& role, bool isActive)
  : username_(username), password_(password), email_(email), firstName_(firstName),
    lastName_(lastName), role_(role), isActive_(isActive) {}

inline unsigned long User::getId() const {
  return id_;
}

inline const std::string& User::getUsername() const {
  return username_;
}

inline void User::setUsername(const std::string& username) {
  username_ = username;
}

inline const std::string& User::getPassword() const {
  return password_;
}

inline void User::setPassword(const std::string& password) {
  password_ = password;
}

inline const std::string& User::getEmail() const {
  return email_;
}

inline void User::setEmail(const std::string& email) {
  email_ = email;
}

inline const std::string& User::getFirstName() const {
  return firstName_;
}

inline void User::setFirstName(const std::string& firstName) {
  firstName_ = firstName;
}

inline const std::string& User::getLastName() const {
  return lastName_;
}

inline void User::setLastName(const std::string& lastName) {
  lastName_ = lastName;
}

inline const std::string& User::getRole() const {
  return role_;
}

inline void User::setRole(const std::string& role) {
  role_ = role;
}

inline bool User::isActive() const {
  return isActive_;
}

inline void User::setActive(bool active) {
  isActive_ = active;
}

inline std::chrono::system_clock::time_point User::getCreatedAt() const {
  return createdAt_;
}

inline std::chrono::system_clock::time_point User::getUpdatedAt() const {
  return updatedAt_;
}

#endif // USER_H
