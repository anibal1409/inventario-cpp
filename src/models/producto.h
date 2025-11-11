#ifndef PRODUCTO_H
#define PRODUCTO_H

#include <odb/core.hxx>
#include <odb/traits.hxx>
#include <string>

#pragma db object
class Producto {
public:
  Producto() = default;
  Producto(const std::string& nombre, double precio);

  const std::string& getNombre() const;
  void setNombre(const std::string& nombre);

  double getPrecio() const;
  void setPrecio(double precio);

private:
  friend class odb::access;

#pragma db id auto
  unsigned long id_;
  std::string nombre_;
  double precio_ = 0.0;
};

inline Producto::Producto(const std::string& nombre, double precio)
  : nombre_(nombre), precio_(precio) {}

inline const std::string& Producto::getNombre() const {
  return nombre_;
}

inline void Producto::setNombre(const std::string& nombre) {
  nombre_ = nombre;
}

inline double Producto::getPrecio() const {
  return precio_;
}

inline void Producto::setPrecio(double precio) {
  precio_ = precio;
}

#endif // PRODUCTO_H
