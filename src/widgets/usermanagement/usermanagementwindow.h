#ifndef USERMANAGEMENTWINDOW_H
#define USERMANAGEMENTWINDOW_H

#include <QMainWindow>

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
  Ui::UserManagementWindow* ui;
};

#endif // USERMANAGEMENTWINDOW_H
