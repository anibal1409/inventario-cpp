#include "usermanagementwindow.h"

#include "./ui_usermanagementwindow.h"

#include <QAction>
#include <QHeaderView>
#include <QMenu>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QToolButton>

#include "core/database/database_config.h"
#include "viewmodels/user_vm.h"

namespace {
QString normalize(const QString& value) {
  return value.trimmed().toLower();
}

QString roleKeyForText(const QString& text) {
  const QString normalized = text.trimmed().toLower();
  if (normalized == QStringLiteral("administrador")) {
    return QStringLiteral("admin");
  }
  if (normalized == QStringLiteral("gerente")) {
    return QStringLiteral("manager");
  }
  if (normalized == QStringLiteral("vendedor")) {
    return QStringLiteral("salesperson");
  }
  return QString();
}
} // namespace

UserManagementWindow::UserManagementWindow(QWidget* parent)
  : QMainWindow(parent), ui(new Ui::UserManagementWindow) {
  ui->setupUi(this);
  ui->usersTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
  initializeServices();
  setupFilters();
  loadUsers();
}

UserManagementWindow::~UserManagementWindow() {
  delete ui;
}

void UserManagementWindow::initializeServices() {
  try {
    database_ = DatabaseConnectionFactory::getDatabase();
    userService_ = std::make_unique<UserService>(database_);
  } catch (const std::exception& ex) {
    showError(tr("Error al inicializar servicios: %1").arg(ex.what()));
  }
}

void UserManagementWindow::loadUsers() {
  if (!userService_) {
    return;
  }

  allUsers_ = userService_->getUserViewModels();
  applyFilters();
}

void UserManagementWindow::applyFilters() {
  filteredUsers_.clear();

  if (allUsers_.empty()) {
    refreshUsersTable(filteredUsers_);
    return;
  }

  const QString searchTerm = normalize(ui->searchLineEdit->text());
  const QString roleText = ui->roleComboBox->currentText();
  const QString roleKey = roleKeyForText(roleText);

  for (const auto& user : allUsers_) {
    if (!searchTerm.isEmpty()) {
      const QString combined =
        QString::fromStdString(user.username + " " + user.fullName + " " + user.email).toLower();
      if (!combined.contains(searchTerm)) {
        continue;
      }
    }

    if (!roleKey.isEmpty() && QString::fromStdString(user.role) != roleKey) {
      continue;
    }

    filteredUsers_.push_back(user);
  }

  refreshUsersTable(filteredUsers_);
}

void UserManagementWindow::refreshUsersTable(const std::vector<UserVM>& data) {
  ui->usersTable->clearContents();
  ui->usersTable->setRowCount(static_cast<int>(data.size()));

  int row = 0;
  for (const auto& vm : data) {
    auto setItem = [&](int column, const QString& value) {
      auto* item = new QTableWidgetItem(value);
      item->setFlags(item->flags() ^ Qt::ItemIsEditable);
      ui->usersTable->setItem(row, column, item);
    };

    setItem(0, QString::number(vm.id));
    setItem(1, QString::fromStdString(vm.username));
    setItem(2, QString::fromStdString(vm.fullName));
    setItem(3, QString::fromStdString(vm.email));
    setItem(4, QString::fromStdString(vm.roleText));
    setItem(5, QString::fromStdString(vm.statusText));
    setItem(6, QString::fromStdString(vm.createdAt));
    setItem(7, QString::fromStdString(vm.updatedAt));

    auto* actionButton = new QToolButton(ui->usersTable);
    actionButton->setText(QStringLiteral("⋮"));
    actionButton->setAutoRaise(true);
    actionButton->setPopupMode(QToolButton::InstantPopup);

    auto* menu = new QMenu(actionButton);
    auto* viewAction = menu->addAction(tr("Ver"));
    auto* editAction = menu->addAction(tr("Editar"));
    auto* deleteAction = menu->addAction(tr("Eliminar"));
    auto* toggleAction = menu->addAction(vm.isActive ? tr("Desactivar") : tr("Activar"));

    connect(viewAction, &QAction::triggered, this,
            [this, row]() { handleViewUser(filteredUsers_[row]); });
    connect(editAction, &QAction::triggered, this,
            [this, row]() { handleEditUser(filteredUsers_[row]); });
    connect(deleteAction, &QAction::triggered, this,
            [this, row]() { handleDeleteUser(filteredUsers_[row]); });
    connect(toggleAction, &QAction::triggered, this,
            [this, row]() { handleToggleActiveUser(filteredUsers_[row]); });

    actionButton->setMenu(menu);
    ui->usersTable->setCellWidget(row, 8, actionButton);

    ++row;
  }

  if (ui->usersTable->columnCount() > 0) {
    ui->usersTable->horizontalHeader()->setSectionResizeMode(ui->usersTable->columnCount() - 1,
                                                             QHeaderView::ResizeToContents);
  }
}

void UserManagementWindow::showError(const QString& message) {
  QMessageBox::critical(this, tr("Error"), message);
  statusBar()->showMessage(message, 5000);
}

void UserManagementWindow::handleViewUser(const UserVM& user) {
  QMessageBox::information(
    this, tr("Ver usuario"),
    tr("Mostrando información de %1").arg(QString::fromStdString(user.username)));
}

void UserManagementWindow::handleEditUser(const UserVM& user) {
  QMessageBox::information(this, tr("Editar usuario"),
                           tr("Editar a %1").arg(QString::fromStdString(user.username)));
}

void UserManagementWindow::handleDeleteUser(const UserVM& user) {
  QMessageBox::information(this, tr("Eliminar usuario"),
                           tr("Eliminar a %1").arg(QString::fromStdString(user.username)));
}

void UserManagementWindow::handleToggleActiveUser(const UserVM& user) {
  const QString actionText = user.isActive ? tr("Desactivar") : tr("Activar");
  QMessageBox::information(
    this, tr("Cambiar estado"),
    tr("%1 usuario %2").arg(actionText, QString::fromStdString(user.username)));
}

void UserManagementWindow::setupFilters() {
  connect(ui->searchLineEdit, &QLineEdit::textChanged, this,
          [this](const QString&) { applyFilters(); });
  connect(ui->roleComboBox, qOverload<int>(&QComboBox::currentIndexChanged), this,
          [this](int) { applyFilters(); });
}
