#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <memory>
#include <string>

namespace odb {
namespace mysql {
class database;
} // namespace mysql
} // namespace odb

/**
 * @brief Administrador de conexiones ODB a la base de datos MySQL.
 *
 * Envuelve la creación y cierre de la instancia `odb::mysql::database` y
 * expone utilidades para consultar su estado.
 */
class DatabaseManager {
public:
  /**
   * @brief Construye el administrador con estado desconectado.
   */
  DatabaseManager();

  /**
   * @brief Cierra la conexión al destruir el objeto.
   */
  ~DatabaseManager();

  /**
   * @brief Abre una conexión con los parámetros proporcionados.
   *
   * @param host Host o IP del servidor.
   * @param user Usuario de base de datos.
   *  @param password Contraseña del usuario.
   * @param database Nombre de la base de datos a seleccionar.
   * @param port Puerto del servidor MySQL.
   * @return true si la conexión se establece; false en caso contrario.
   */
  bool openConnection(const std::string& host, const std::string& user, const std::string& password,
                      const std::string& database, unsigned int port = 3306);

  /**
   * @brief Cierra y limpia la conexión actual.
   */
  void closeConnection();

  /**
   * @brief Indica si existe una conexión activa.
   */
  bool isConnected() const;

  /**
   * @brief Devuelve el último error producido.
   */
  const std::string& getLastError() const;

  /**
   * @brief Recupera la instancia ODB compartida.
   */
  std::shared_ptr<odb::mysql::database> getDatabase() const;

private:
  std::shared_ptr<odb::mysql::database> database_;
  std::string lastError_;
  bool isConnected_;
};

#endif // DATABASE_MANAGER_H
