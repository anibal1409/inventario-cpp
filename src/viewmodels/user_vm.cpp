#include "viewmodels/user_vm.h"

namespace {
std::string translateRole(const std::string& role) {
  if (role == "admin") {
    return "Administrador";
  }
  if (role == "manager") {
    return "Gerente";
  }
  if (role == "salesperson") {
    return "Vendedor";
  }
  return role.empty() ? "Desconocido" : role;
}
} // namespace

UserVM UserViewModelMapper::map(const User& user) {
  UserVM vm;
  vm.id = user.getId();
  vm.username = user.getUsername();
  vm.fullName = user.getFirstName() + " " + user.getLastName();
  vm.email = user.getEmail();
  vm.role = user.getRole();
  vm.roleText = translateRole(user.getRole());
  vm.isActive = user.isActive();
  vm.statusText = user.isActive() ? "Activo" : "Inactivo";
  vm.createdAt = user.getCreatedAt();
  vm.updatedAt = user.getUpdatedAt();
  return vm;
}

UserVM UserViewModelMapper::map(const UserListView& view) {
  UserVM vm;
  vm.id = view.id;
  vm.username = view.username;
  vm.fullName = view.firstName + " " + view.lastName;
  vm.email = view.email;
  vm.role = view.role;
  vm.roleText = translateRole(view.role);
  vm.isActive = view.isActive;
  vm.statusText = view.isActive ? "Activo" : "Inactivo";
  vm.createdAt = view.createdAt;
  vm.updatedAt = view.updatedAt;
  return vm;
}
