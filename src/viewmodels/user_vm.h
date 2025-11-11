#ifndef USER_VM_H
#define USER_VM_H

#include <string>

#include <odb/core.hxx>

#include "models/user.h"

struct UserListView;

/**
 * @brief Modelo preparado para la capa de presentación de usuarios.
 */
struct UserVM {
  unsigned long id = 0;
  std::string username;
  std::string fullName;
  std::string email;
  std::string role;
  std::string roleText;
  bool isActive = false;
  std::string statusText;
  std::string createdAt;
  std::string updatedAt;
};

/**
 * @brief Utilidad para convertir modelos de dominio `User` en `UserVM`.
 */
class UserViewModelMapper {
public:
  static UserVM map(const User& user);
  static UserVM map(const struct UserListView& view);
};

/**
 * @brief Vista ODB que obtiene columnas necesarias para la capa de presentación.
 */
#pragma db view object(User)
struct UserListView {
#pragma db column("id")
  unsigned long id;

#pragma db column("username")
  std::string username;

#pragma db column("first_name")
  std::string firstName;

#pragma db column("last_name")
  std::string lastName;

#pragma db column("email")
  std::string email;

#pragma db column("role")
  std::string role;

#pragma db column("is_active")
  bool isActive;

#pragma db column("DATE_FORMAT(created_at, '%Y-%m-%d %H:%i:%s')")
  std::string createdAt;

#pragma db column("DATE_FORMAT(updated_at, '%Y-%m-%d %H:%i:%s')")
  std::string updatedAt;
};

#endif // USER_VM_H
