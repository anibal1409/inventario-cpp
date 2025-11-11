cmake_minimum_required(VERSION 3.16)

project(inventario VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_AUTOUIC_SEARCH_PATHS ${CMAKE_CURRENT_SOURCE_DIR}/ui)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BUILD_DOCS OFF CACHE BOOL "Disable docs for dotenv-cpp" FORCE)
set(BUILD_TESTS OFF CACHE BOOL "Disable tests for dotenv-cpp" FORCE)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/dotenv-cpp)

find_program(ODB_COMPILER odb REQUIRED)
find_path(
  ODB_GCC_PLUGIN_DIR
  NAMES odb.so
  PATHS
    /usr/lib/gcc/x86_64-linux-gnu/13/plugin
    /usr/lib/gcc/x86_64-linux-gnu/12/plugin
  REQUIRED
)

set(ODB_HEADERS
  ${CMAKE_CURRENT_SOURCE_DIR}/src/models/producto.h
  ${CMAKE_CURRENT_SOURCE_DIR}/src/models/user.h
  ${CMAKE_CURRENT_SOURCE_DIR}/src/viewmodels/user_vm.h
)

set(ODB_GENERATED_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated/odb)
set(ODB_GENERATED_SOURCES)
set(ODB_GENERATED_HEADERS)

foreach(ODB_HEADER ${ODB_HEADERS})
  get_filename_component(ODB_NAME ${ODB_HEADER} NAME_WE)
  set(ODB_CXX ${ODB_GENERATED_DIR}/${ODB_NAME}-odb.cxx)
  set(ODB_HXX ${ODB_GENERATED_DIR}/${ODB_NAME}-odb.hxx)

  set(USER_COPY_COMMANDS)
  if(ODB_NAME STREQUAL "user")
    set(USER_COPY_COMMANDS
      COMMAND ${CMAKE_COMMAND} -E make_directory ${ODB_GENERATED_DIR}/models
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
              ${ODB_GENERATED_DIR}/user-odb.hxx ${ODB_GENERATED_DIR}/models/user-odb.hxx
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
              ${ODB_GENERATED_DIR}/user-odb.cxx ${ODB_GENERATED_DIR}/models/user-odb.cxx
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
              ${ODB_GENERATED_DIR}/user-odb.ixx ${ODB_GENERATED_DIR}/models/user-odb.ixx
    )
  endif()

  add_custom_command(
    OUTPUT ${ODB_CXX} ${ODB_HXX}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${ODB_GENERATED_DIR}
    COMMAND ${CMAKE_COMMAND} -E env
            ODB_GCC_PLUGIN_PATH=${ODB_GCC_PLUGIN_DIR}
            ${ODB_COMPILER}
            --database mysql
            --generate-query
            --generate-schema
            --std c++14
            --output-dir ${ODB_GENERATED_DIR}
            -I${CMAKE_CURRENT_SOURCE_DIR}/src
            ${ODB_HEADER}
    ${USER_COPY_COMMANDS}
    DEPENDS ${ODB_HEADER}
    COMMENT "Ejecutando ODB para ${ODB_HEADER}"
    VERBATIM
  )

  list(APPEND ODB_GENERATED_SOURCES ${ODB_CXX})
  list(APPEND ODB_GENERATED_HEADERS ${ODB_HXX})
endforeach()

set(PROJECT_SOURCES
  src/app/main.cpp
  src/widgets/mainwindow/mainwindow.cpp
  src/widgets/mainwindow/mainwindow.h
  src/widgets/usermanagement/usermanagementwindow.cpp
  src/widgets/usermanagement/usermanagementwindow.h
  src/core/database/database_manager.cpp
  src/core/database/database_manager.h
  src/core/database/odb_session.cpp
  src/core/database/odb_session.h
  src/viewmodels/user_vm.cpp
  src/viewmodels/user_vm.h
  src/core/database/database_config.cpp
  src/core/database/database_config.h
  src/services/user_service.cpp
  src/services/user_service.h
  src/models/producto.h
  src/models/user.h
  ${ODB_GENERATED_SOURCES}
  ui/mainwindow.ui
  ui/usermanagementwindow.ui
)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Core)

include_directories(
  src
  ${CMAKE_CURRENT_SOURCE_DIR}/src/models
  ${CMAKE_CURRENT_SOURCE_DIR}/src/viewmodels
  ${ODB_GENERATED_DIR}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
  qt_add_executable(
    inventario
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
  )
else()
  if(ANDROID)
    add_library(
      inventario
      SHARED
      ${PROJECT_SOURCES}
    )
  else()
    add_executable(
      inventario
      ${PROJECT_SOURCES}
    )
  endif()
endif()

find_library(ODB_LIB NAMES odb REQUIRED)
find_library(ODB_MYSQL_LIB NAMES odb-mysql REQUIRED)
find_library(MYSQL_LIB NAMES mysqlclient REQUIRED)

target_link_libraries(
  inventario
  PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    ${ODB_LIB}
    ${ODB_MYSQL_LIB}
    ${MYSQL_LIB}
    dotenv
)

add_executable(
  seed_users
  tools/seed_users.cpp
  src/core/database/database_manager.cpp
  src/core/database/odb_session.cpp
  src/core/database/database_config.cpp
  src/viewmodels/user_vm.cpp
  src/services/user_service.cpp
  ${ODB_GENERATED_SOURCES}
)

target_include_directories(
  seed_users
  PRIVATE
    src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/models
    ${ODB_GENERATED_DIR}
)

target_link_libraries(
  seed_users
  PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    ${ODB_LIB}
    ${ODB_MYSQL_LIB}
    ${MYSQL_LIB}
    dotenv
)

if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.inventario)
endif()

set_target_properties(
  inventario
  PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)

install(
  TARGETS inventario
  BUNDLE DESTINATION .
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
  qt_finalize_executable(inventario)
endif()
