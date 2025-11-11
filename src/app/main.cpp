// #include "widgets/mainwindow/mainwindow.h"
#include "widgets/usermanagement/usermanagementwindow.h"

#include <QApplication>

int main(int argc, char* argv[]) {
  QApplication a(argc, argv);
  // MainWindow w;
  UserManagementWindow w;
  //   w.show();
  w.showMaximized();
  return a.exec();
}
