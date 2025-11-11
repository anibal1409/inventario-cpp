#ifndef USERMANAGEMENTWINDOW_H
#define USERMANAGEMENTWINDOW_H

#include <QMainWindow>
#include <memory>
#include <vector>

#include "services/user_service.h"

namespace odb {
namespace mysql {
class database;
} // namespace mysql
} // namespace odb

QT_BEGIN_NAMESPACE
namespace Ui {
class UserManagementWindow;
}
QT_END_NAMESPACE

class UserManagementWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit UserManagementWindow(QWidget* parent = nullptr);
  ~UserManagementWindow();

private:
  void initializeServices();
  void loadUsers();
  void applyFilters();
  void refreshUsersTable(const std::vector<UserVM>& data);
  void setupFilters();
  void showError(const QString& message);
  void handleViewUser(const UserVM& user);
  void handleEditUser(const UserVM& user);
  void handleDeleteUser(const UserVM& user);
  void handleToggleActiveUser(const UserVM& user);

  Ui::UserManagementWindow* ui;
  std::shared_ptr<odb::mysql::database> database_;
  std::unique_ptr<UserService> userService_;
  std::vector<UserVM> allUsers_;
  std::vector<UserVM> filteredUsers_;
};

#endif // USERMANAGEMENTWINDOW_H
