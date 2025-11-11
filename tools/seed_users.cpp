#include <QCoreApplication>
#include <QString>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include <odb/mysql/database.hxx>

#include "core/database/database_config.h"
#include "models/user.h"
#include "services/user_service.h"

namespace {
/**
 * @brief Datos necesarios para sembrar usuarios iniciales.
 */
struct SeedUserData {
  std::string username;
  std::string password;
  std::string email;
  std::string firstName;
  std::string lastName;
  std::string role;
};

} // namespace

/**
 * @brief Ejecutable que crea usuarios base en la base de datos.
 *
 * Lee credenciales desde la configuración (.env), reutiliza `UserService`
 * para evitar duplicidades y genera usuarios con roles admin, manager
 * y salesperson si aún no existen.
 */
int main(int argc, char* argv[]) {
  QCoreApplication app(argc, argv);

  std::shared_ptr<odb::mysql::database> db;
  try {
    db = DatabaseConnectionFactory::getDatabase();
  } catch (const std::exception& ex) {
    std::cerr << "Error al inicializar la conexión: " << ex.what() << '\n';
    return 1;
  }

  const std::vector<SeedUserData> seedUsers = {
    {"admin", "Admin1234", "admin@example.com", "Ana", "Administrador", "admin"},
    {"manager", "Manager1234", "manager@example.com", "Mario", "Gerente", "manager"},
    {"sales", "Sales1234", "sales@example.com", "Sofia", "Vendedora", "salesperson"}};

  try {
    UserService userService(db);

    for (const auto& seed : seedUsers) {
      auto existing = userService.findByUsername(seed.username);
      if (existing.has_value()) {
        std::cout << "Usuario " << seed.username << " ya existe. Se omite." << '\n';
        continue;
      }

      User userModel(seed.username, seed.password, seed.email, seed.firstName, seed.lastName,
                     seed.role, true);

      userService.createUser(userModel);

      std::cout << "Usuario " << seed.username << " creado con éxito." << '\n';
    }
  } catch (const odb::exception& ex) {
    std::cerr << "Error durante la siembra de usuarios: " << ex.what() << '\n';
    return 1;
  } catch (const std::exception& ex) {
    std::cerr << "Error inesperado durante la siembra: " << ex.what() << '\n';
    return 1;
  }

  std::cout << "Siembra de usuarios completada." << std::endl;
  return 0;
}
