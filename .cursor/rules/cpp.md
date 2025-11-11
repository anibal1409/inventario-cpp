# Reglas de Desarrollo para C++

## Nomenclatura y Estilo

### Indentación
- **SIEMPRE** usar indentación de **2 espacios**
- **NUNCA** usar tabs para indentación
- El proyecto incluye `.editorconfig` y `.clang-format` para mantener consistencia

### Variables y Funciones
- Usar **camelCase** para nombres de variables y funciones
- Usar **PascalCase** para nombres de clases y estructuras
- Usar **UPPER_SNAKE_CASE** para constantes y macros
- Prefijos para miembros privados: usar `m_` seguido de camelCase (ej: `m_myVariable`)

### Archivos y Headers
- Nombres de archivos en **snake_case** (ej: `my_class.cpp`, `my_class.h`)
- Un archivo header por clase
- Incluir guards de header: `#ifndef NOMBRE_ARCHIVO_H` y `#define NOMBRE_ARCHIVO_H`
- Preferir `#pragma once` cuando sea posible (dependiendo del estándar utilizado)

## Gestión de Memoria

### Punteros Inteligentes
- **SIEMPRE** usar punteros inteligentes (`unique_ptr`, `shared_ptr`) en lugar de punteros raw
- Preferir `unique_ptr` sobre `shared_ptr` cuando sea posible
- **NUNCA** usar `new` y `delete` directamente
- **NUNCA** usar `malloc` y `free`

### RAII (Resource Acquisition Is Initialization)
- Aplicar el principio RAII para todos los recursos
- Usar objetos con destructores para gestión automática de recursos
- Los constructores deben adquirir recursos, los destructores deben liberarlos

## Manejo de Errores

### Excepciones
- Usar excepciones para manejo de errores excepcionales
- **NO** usar excepciones para control de flujo normal
- Especificar excepciones en documentación cuando sea relevante
- Usar `noexcept` para funciones que garantizan no lanzar excepciones

### Códigos de Retorno
- Para funciones que pueden fallar frecuentemente, considerar códigos de retorno o `optional`
- Preferir `optional<T>` o `expected<T, E>` (C++23) sobre retornar valores mágicos

## Const Correctness

### Inmutabilidad
- Usar `const` siempre que sea posible
- Preferir `const` por referencia para parámetros de solo lectura
- Usar `constexpr` para valores calculados en tiempo de compilación
- Usar `const` en métodos que no modifican el estado del objeto

### Referencias
- Preferir referencias (`const T&` o `T&`) sobre punteros cuando no se necesite nullabilidad
- Usar referencias rvalue (`T&&`) para move semantics cuando sea apropiado

## Estándares y Compilación

### Versión de C++
- Especificar claramente el estándar de C++ utilizado (C++11, C++14, C++17, C++20, C++23)
- Usar características modernas del estándar cuando estén disponibles
- Documentar dependencias y requisitos de compilación

### Compilación
- Habilitar todos los warnings del compilador (`-Wall -Wextra -Wpedantic`)
- Tratar warnings como errores en builds de producción (`-Werror`)
- Usar herramientas de análisis estático cuando sea posible

## Estructura de Código

### Headers
- Incluir solo lo necesario en headers
- Usar forward declarations cuando sea posible
- Organizar includes en este orden:
  1. Headers del mismo proyecto
  2. Headers de librerías de terceros
  3. Headers estándar de C++
  4. Headers de C (cuando sea necesario)

### Namespaces
- **SIEMPRE** usar `using namespace std;` para evitar repetir el prefijo `std::` en el código
- Usar namespaces para organizar código relacionado del proyecto y evitar repetición de prefijos de librerías
- Aplicar `using namespace` para otras librerías cuando sea apropiado para mantener el código limpio y legible

### Organización
- Mantener clases cohesivas y con responsabilidad única
- Separar interfaz de implementación

## Documentación

### Idioma y Estilo
- **SIEMPRE** documentar todo el código en **ESPAÑOL**
- Todos los comentarios, documentación de funciones, clases y variables deben estar en español
- Usar comentarios descriptivos que expliquen el propósito y funcionamiento del código
- Documentar parámetros, valores de retorno y excepciones en la documentación de funciones
- Incluir comentarios en secciones complejas del código explicando la lógica

## Prácticas Específicas

### STL y Librerías Estándar
- Preferir algoritmos de la STL sobre bucles manuales cuando sea posible
- Usar `auto` para tipos complejos o cuando el tipo sea obvio
- Usar range-based for loops cuando sea apropiado

### Inicialización
- Usar inicialización uniforme (`{}`) cuando sea posible
- Preferir inicialización en lista de miembros sobre asignación en constructor

### Move Semantics
- Implementar move constructor y move assignment operator para clases que manejan recursos
- Usar `move` cuando transfieras ownership de objetos

## ViewModel Guidelines
- Coloca los view models en `src/viewmodels/` y utiliza el sufijo `VM` (por ejemplo, `UserVM`).
- Proporciona un mapper dedicado (`FooViewModelMapper`) que convierta el modelo de dominio en el view model, calculando propiedades derivadas (ej.: `statusText`, `roleText`, `fullName`).
- Evita calcular textos o lógica de presentación en la UI; utiliza las propiedades expuestas por el view model.
- Reutiliza los view models en todos los puntos de la aplicación que interactúen con la vista.

## Cumplimiento Obligatorio

- **ANTES** de cualquier implementación, revisar y aplicar todas las reglas aplicables
- Estas reglas son **OBLIGATORIAS** y garantizan:
  - Consistencia en el código
  - Mantenibilidad del proyecto
  - Prevención de errores comunes (memory leaks, undefined behavior)
  - Mejor rendimiento y seguridad
