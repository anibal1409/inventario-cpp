/**
 * @file menu.h
 * @brief Sistema de menús para la interfaz CLI
 *
 * Proporciona una clase para crear menús interactivos en la consola.
 */

#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>

using namespace std;

/**
 * @struct MenuItem
 * @brief Representa un ítem de menú con su acción asociada
 */
struct MenuItem {
  int id;             ///< Identificador único del ítem
  string text;        ///< Texto a mostrar
  string description; ///< Descripción del ítem
  void (*action)();   ///< Función a ejecutar al seleccionar
};

/**
 * @class Menu
 * @brief Sistema de menús interactivo para CLI
 *
 * Permite crear menús jerárquicos con múltiples opciones.
 * Cada opción puede ejecutar una función específica.
 */
class Menu {
private:
  string m_title;           ///< Título del menú
  vector<MenuItem> m_items; ///< Lista de ítems del menú
  bool m_isActive;          ///< Indica si el menú está activo

public:
  /**
   * @brief Constructor
   * @param title Título del menú
   */
  Menu(const string& title);

  /**
   * @brief Destructor
   */
  ~Menu();

  /**
   * @brief Agregar ítem al menú
   * @param id Identificador único
   * @param text Texto a mostrar
   * @param description Descripción del ítem
   * @param action Función a ejecutar
   */
  void addItem(int id, const string& text, const string& description, void (*action)());

  /**
   * @brief Mostrar el menú en pantalla
   */
  void display() const;

  /**
   * @brief Ejecutar el menú (bucle principal)
   *
   * Muestra el menú y espera la selección del usuario.
   * Ejecuta la acción correspondiente y repite hasta salir.
   */
  void run();

  /**
   * @brief Salir del menú
   */
  void exit();

  /**
   * @brief Limpiar la pantalla
   */
  static void clearScreen();

  /**
   * @brief Mostrar header del sistema
   * @param title Título a mostrar
   */
  static void showHeader(const string& title);

  /**
   * @brief Mostrar footer del sistema
   * @param message Mensaje opcional
   */
  static void showFooter(const string& message = "");
};

#endif // MENU_H
