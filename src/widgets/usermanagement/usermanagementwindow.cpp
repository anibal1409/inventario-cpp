#include "usermanagementwindow.h"

#include "./ui_usermanagementwindow.h"

UserManagementWindow::UserManagementWindow(QWidget* parent)
  : QMainWindow(parent), ui(new Ui::UserManagementWindow) {
  ui->setupUi(this);
}

UserManagementWindow::~UserManagementWindow() {
  delete ui;
}
