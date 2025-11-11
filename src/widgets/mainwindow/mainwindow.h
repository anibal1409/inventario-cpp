#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <memory>
#include "core/database/database_manager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

namespace odb {
namespace mysql {
class database;
} // namespace mysql
} // namespace odb

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  MainWindow(QWidget* parent = nullptr);
  ~MainWindow();

private slots:
  void on_btnConectar_clicked();

private:
  void loadEnvironmentDefaults();
  QString valueFromEnv(const char* key, const QString& fallback) const;

  Ui::MainWindow* ui;
  DatabaseManager* m_databaseManager;
  std::shared_ptr<odb::mysql::database> m_odbDatabase;
};
#endif // MAINWINDOW_H
