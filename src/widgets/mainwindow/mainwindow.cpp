#include "mainwindow.h"

#include <dotenv.h>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QMessageBox>
#include <QString>
#include <QStringList>
#include <algorithm>
#include <cstdlib>
#include <odb/exceptions.hxx>
#include <string>

#include "./ui_mainwindow.h"
#include "core/database/odb_session.h"

using namespace std;

MainWindow::MainWindow(QWidget* parent)
  : QMainWindow(parent), ui(new Ui::MainWindow), m_databaseManager(nullptr) {
  ui->setupUi(this);
  m_databaseManager = new DatabaseManager();
  loadEnvironmentDefaults();
}
void MainWindow::loadEnvironmentDefaults() {
  const QString appDir = QCoreApplication::applicationDirPath();
  const QStringList candidates = {QDir(appDir).filePath(".env"), QDir(appDir).filePath("../.env"),
                                  QDir(appDir).filePath("../../.env"),
                                  QDir(appDir).filePath("../../../.env")};

  bool loaded = false;
  for (const QString& path : candidates) {
    const QFileInfo info(path);
    if (info.exists() && info.isFile()) {
      try {
        const std::string pathStr = path.toStdString();
        dotenv::init(pathStr.c_str());
        loaded = true;
        break;
      } catch (const std::exception&) {
        // Continuar probando con otras rutas.
      }
    }
  }

  if (!loaded) {
    try {
      dotenv::init();
    } catch (const std::exception&) {
      // Si falla, continuamos con los valores por defecto.
    }
  }

  ui->txtHost->setText(valueFromEnv("DB_HOST", ui->txtHost->text()));
  ui->txtUsuario->setText(valueFromEnv("DB_USER", ui->txtUsuario->text()));
  ui->txtPassword->setText(valueFromEnv("DB_PASSWORD", ui->txtPassword->text()));
  ui->txtDatabase->setText(valueFromEnv("DB_NAME", ui->txtDatabase->text()));

  bool ok = false;
  const QString portValue = valueFromEnv("DB_PORT", QString::number(ui->spinPort->value()));
  const int port = portValue.toInt(&ok);
  if (ok) {
    const int clampedPort = std::clamp(port, ui->spinPort->minimum(), ui->spinPort->maximum());
    ui->spinPort->setValue(clampedPort);
  }
}

QString MainWindow::valueFromEnv(const char* key, const QString& fallback) const {
  if (const char* raw = std::getenv(key)) {
    if (raw[0] != '\0') {
      return QString::fromUtf8(raw);
    }
  }
  return fallback;
}

MainWindow::~MainWindow() {
  if (m_databaseManager) {
    delete m_databaseManager;
  }
  delete ui;
}

void MainWindow::on_btnConectar_clicked() {
  if (!m_databaseManager) {
    QMessageBox::warning(this, "Error", "El gestor de base de datos no está inicializado.");
    return;
  }

  m_odbDatabase.reset();

  // Obtener parámetros de conexión desde los campos de la interfaz
  string host = ui->txtHost->text().toStdString();
  string user = ui->txtUsuario->text().toStdString();
  string password = ui->txtPassword->text().toStdString();
  string database = ui->txtDatabase->text().toStdString();
  unsigned int port = static_cast<unsigned int>(ui->spinPort->value());

  // Validar que los campos obligatorios no estén vacíos
  if (host.empty() || user.empty() || database.empty()) {
    QMessageBox::warning(this, "Error de validación",
                         "Por favor, complete todos los campos obligatorios.");
    return;
  }

  const bool connected = m_databaseManager->openConnection(host, user, password, database, port);

  if (connected) {
    QString infoMessage = QStringLiteral("Se conectó correctamente a la base de datos.");
    QString statusMessage = QStringLiteral("Conectado a la base de datos");

    try {
      m_odbDatabase = OdbSession::create(user, password, database, host, port);
      infoMessage.append(QStringLiteral("\nEl ORM ODB está listo para usarse."));
      statusMessage.append(QStringLiteral(" (ORM disponible)"));
    } catch (const odb::exception& ex) {
      m_odbDatabase.reset();
      const QString odbError = QString::fromUtf8(ex.what());
      infoMessage.append(QStringLiteral("\n\nAdvertencia: el ORM ODB no pudo inicializarse:\n") +
                         odbError);
      statusMessage.append(QStringLiteral(" (sin ORM)"));
    }

    QMessageBox::information(this, "Conexión", infoMessage);
    ui->statusbar->showMessage(statusMessage, 5000);
  } else {
    m_odbDatabase.reset();
    const QString error = QString::fromStdString(m_databaseManager->getLastError());
    QMessageBox::critical(this, "Error de conexión",
                          "No se pudo conectar a la base de datos.\n\n" + error);
    ui->statusbar->showMessage("Error al conectar: " + error, 5000);
  }
}
