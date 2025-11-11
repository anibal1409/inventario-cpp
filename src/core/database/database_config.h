#ifndef DATABASE_CONFIG_H
#define DATABASE_CONFIG_H

#include <memory>
#include <string>
#include <vector>

namespace odb {
namespace mysql {
class database;
} // namespace mysql
} // namespace odb

/**
 * @brief Estructura que contiene los parámetros de conexión a la base de datos.
 */
struct DatabaseConfig {
  std::string host = "localhost";
  std::string user = "root";
  std::string password;
  std::string database = "estructura";
  unsigned int port = 3306;
};

/**
 * @brief Utilidad para cargar la configuración de la base de datos desde el entorno.
 */
class DatabaseConfigLoader {
public:
  /**
   * @brief Carga la configuración utilizando variables de entorno.
   *
   * Intenta inicializar dotenv buscando un archivo `.env` en los paths
   * especificados; si no se encuentra, lee directamente las variables
   * del entorno del sistema.
   *
   * @param searchPaths Rutas (absolutas o relativas) donde buscar `.env`.
   * @return Configuración resultante con valores y defaults aplicados.
   */
  static DatabaseConfig fromEnvironment(const std::vector<std::string>& searchPaths = {});
};

/**
 * @brief Fábrica responsable de proporcionar una única instancia compartida de base de datos.
 *
 * Garantiza que, dentro del proceso, solo se construya una conexión `odb::mysql::database`
 * reutilizable por todos los consumidores.
 */
class DatabaseConnectionFactory {
public:
  /**
   * @brief Obtiene (o crea) la conexión compartida.
   * @param searchPaths Rutas para localizar el archivo `.env` la primera vez.
   * @return Instancia compartida lista para usarse.
   */
  static std::shared_ptr<odb::mysql::database> getDatabase(
    const std::vector<std::string>& searchPaths = {});

  /**
   * @brief Devuelve la configuración utilizada para construir la conexión.
   * @return Configuración en uso.
   */
  static DatabaseConfig getConfig();
};

#endif // DATABASE_CONFIG_H
