#include "core/database/database_config.h"

#include <dotenv.h>

#include <cstdlib>
#include <filesystem>
#include <limits>
#include <mutex>

#include <odb/mysql/database.hxx>

namespace {
void initializeDotenv(const std::vector<std::string>& searchPaths) {
  static std::once_flag flag;
  std::call_once(flag, [paths = searchPaths]() {
    namespace fs = std::filesystem;

    for (const auto& entry : paths) {
      fs::path candidate(entry);
      if (!candidate.is_absolute()) {
        candidate = fs::current_path() / candidate;
      }

      std::error_code ec;
      if (fs::is_directory(candidate, ec)) {
        candidate /= ".env";
      }

      if (fs::exists(candidate, ec) && fs::is_regular_file(candidate, ec)) {
        try {
          dotenv::init(candidate.string().c_str());
          return;
        } catch (...) {
          // Intentar con el siguiente path.
        }
      }
    }

    try {
      dotenv::init();
    } catch (...) {
      // Si no se encuentra .env se continúa con el entorno actual.
    }
  });
}

unsigned int parsePort(const char* value, unsigned int fallback) {
  if (!value) {
    return fallback;
  }

  char* end = nullptr;
  const unsigned long parsed = std::strtoul(value, &end, 10);
  if (end == value || parsed == 0 || parsed > std::numeric_limits<unsigned int>::max()) {
    return fallback;
  }
  return static_cast<unsigned int>(parsed);
}

std::string readEnvOrDefault(const char* key, const std::string& fallback) {
  if (const char* value = std::getenv(key)) {
    if (*value != '\0') {
      return value;
    }
  }
  return fallback;
}

std::vector<std::string> buildSearchPaths(const std::vector<std::string>& provided) {
  std::vector<std::string> paths = provided;
  if (paths.empty()) {
    paths = {".", "..", "../..", "../../.."};
  }

  const auto addPath = [&](const std::filesystem::path& path) {
    if (path.empty()) {
      return;
    }
    std::error_code ec;
    const auto canonical = std::filesystem::weakly_canonical(path, ec);
    const std::string normalized = ec ? path.string() : canonical.string();
    if (std::find(paths.begin(), paths.end(), normalized) == paths.end()) {
      paths.push_back(normalized);
    }
  };

  addPath(std::filesystem::current_path());

  std::error_code ec;
  const auto exe = std::filesystem::read_symlink("/proc/self/exe", ec);
  if (!ec) {
    auto dir = exe.parent_path();
    for (int i = 0; i < 4 && !dir.empty(); ++i) {
      addPath(dir);
      dir = dir.parent_path();
    }
  }

  return paths;
}

DatabaseConfig cachedConfig;
std::shared_ptr<odb::mysql::database> cachedDatabase;
std::once_flag databaseFlag;

} // namespace

DatabaseConfig DatabaseConfigLoader::fromEnvironment(const std::vector<std::string>& searchPaths) {
  std::vector<std::string> paths = buildSearchPaths(searchPaths);

  initializeDotenv(paths);

  DatabaseConfig config;
  config.host = readEnvOrDefault("DB_HOST", config.host);
  config.user = readEnvOrDefault("DB_USER", config.user);
  config.password = readEnvOrDefault("DB_PASSWORD", config.password);
  config.database = readEnvOrDefault("DB_NAME", config.database);
  config.port = parsePort(std::getenv("DB_PORT"), config.port);

  return config;
}

std::shared_ptr<odb::mysql::database> DatabaseConnectionFactory::getDatabase(
  const std::vector<std::string>& searchPaths) {
  std::vector<std::string> paths = buildSearchPaths(searchPaths);

  initializeDotenv(paths);

  std::call_once(databaseFlag, [&]() {
    cachedConfig = DatabaseConfigLoader::fromEnvironment(paths);
    cachedDatabase = std::make_shared<odb::mysql::database>(
      cachedConfig.user, cachedConfig.password, cachedConfig.database, cachedConfig.host,
      cachedConfig.port);
  });

  if (!cachedDatabase) {
    cachedConfig = DatabaseConfigLoader::fromEnvironment(paths);
    cachedDatabase = std::make_shared<odb::mysql::database>(
      cachedConfig.user, cachedConfig.password, cachedConfig.database, cachedConfig.host,
      cachedConfig.port);
  }

  return cachedDatabase;
}

DatabaseConfig DatabaseConnectionFactory::getConfig() {
  if (!cachedDatabase) {
    (void)getDatabase();
  }
  return cachedConfig;
}
