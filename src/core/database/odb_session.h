#ifndef ODB_SESSION_H
#define ODB_SESSION_H

#include <memory>
#include <string>

namespace odb {
namespace mysql {
class database;
} // namespace mysql
} // namespace odb

/**
 * @brief Fábrica ligera para crear instancias de `odb::mysql::database`.
 *
 * Pensada para escenarios donde no se usa `DatabaseManager`, pero se
 * requiere una conexión puntual.
 */
class OdbSession {
public:
  /**
   * @brief Crea y devuelve una instancia compartida de base de datos.
   *
   * @param user Usuario de la base de datos.
   * @param password Contraseña.
   * @param database Nombre de la base de datos.
   * @param host Host del servidor (por defecto `localhost`).
   * @param port Puerto del servidor MySQL.
   * @return Conexión envuelta en `std::shared_ptr`.
   */
  static std::shared_ptr<odb::mysql::database> create(const std::string& user,
                                                      const std::string& password,
                                                      const std::string& database,
                                                      const std::string& host = "localhost",
                                                      unsigned int port = 3306);
};

#endif // ODB_SESSION_H
