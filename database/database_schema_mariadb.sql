-- =====================================================
-- Script de creación de base de datos - MariaDB
-- Sistema de Inventario
-- =====================================================

-- Crear base de datos si no existe
CREATE DATABASE IF NOT EXISTS estructura CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

-- Usar la base de datos
USE estructura;

-- =====================================================
-- Tabla: Usuarios (Users)
-- Almacena información de los usuarios del sistema
-- =====================================================
CREATE TABLE IF NOT EXISTS users (
  id INT AUTO_INCREMENT PRIMARY KEY COMMENT 'Identificador único del usuario',
  username VARCHAR(50) NOT NULL UNIQUE COMMENT 'Nombre de usuario único para login',
  password VARCHAR(255) NOT NULL COMMENT 'Contraseña encriptada del usuario',
  email VARCHAR(100) NOT NULL UNIQUE COMMENT 'Correo electrónico del usuario',
  first_name VARCHAR(100) NOT NULL COMMENT 'Nombre del usuario',
  last_name VARCHAR(100) NOT NULL COMMENT 'Apellido del usuario',
  role ENUM('admin', 'manager', 'salesperson') NOT NULL DEFAULT 'salesperson' COMMENT 'Rol del usuario: admin, manager, salesperson',
  is_active BOOLEAN NOT NULL DEFAULT TRUE COMMENT 'Indica si el usuario está activo',
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP COMMENT 'Fecha y hora de creación del registro',
  updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT 'Fecha y hora de última actualización',

  INDEX idx_username (username),
  INDEX idx_email (email),
  INDEX idx_role (role),
  INDEX idx_is_active (is_active)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='Tabla de usuarios del sistema';

-- =====================================================
-- Tabla: Categorías (Categories)
-- Almacena las categorías de productos
-- =====================================================
CREATE TABLE IF NOT EXISTS categories (
  id INT AUTO_INCREMENT PRIMARY KEY COMMENT 'Identificador único de la categoría',
  name VARCHAR(100) NOT NULL UNIQUE COMMENT 'Nombre de la categoría',
  description TEXT COMMENT 'Descripción detallada de la categoría',
  is_active BOOLEAN NOT NULL DEFAULT TRUE COMMENT 'Indica si la categoría está activa',
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP COMMENT 'Fecha y hora de creación del registro',
  updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT 'Fecha y hora de última actualización',

  INDEX idx_name (name),
  INDEX idx_is_active (is_active)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='Tabla de categorías de productos';

-- =====================================================
-- Tabla: Productos (Products)
-- Almacena información de los productos del inventario
-- =====================================================
CREATE TABLE IF NOT EXISTS products (
  id INT AUTO_INCREMENT PRIMARY KEY COMMENT 'Identificador único del producto',
  name VARCHAR(200) NOT NULL COMMENT 'Nombre del producto',
  description TEXT COMMENT 'Descripción detallada del producto',
  sku VARCHAR(50) UNIQUE COMMENT 'Código SKU único del producto',
  price DECIMAL(10, 2) NOT NULL DEFAULT 0.00 COMMENT 'Precio unitario del producto',
  stock INT NOT NULL DEFAULT 0 COMMENT 'Cantidad disponible en inventario',
  min_stock INT NOT NULL DEFAULT 0 COMMENT 'Stock mínimo para alertas',
  category_id INT NOT NULL COMMENT 'ID de la categoría a la que pertenece',
  is_active BOOLEAN NOT NULL DEFAULT TRUE COMMENT 'Indica si el producto está activo',
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP COMMENT 'Fecha y hora de creación del registro',
  updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT 'Fecha y hora de última actualización',

  FOREIGN KEY (category_id) REFERENCES categories(id) ON DELETE RESTRICT ON UPDATE CASCADE,
  INDEX idx_name (name),
  INDEX idx_sku (sku),
  INDEX idx_category_id (category_id),
  INDEX idx_is_active (is_active),
  INDEX idx_stock (stock)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='Tabla de productos del inventario';

-- =====================================================
-- Tabla: Clientes (Customers)
-- Almacena información de los clientes
-- =====================================================
CREATE TABLE IF NOT EXISTS customers (
  id INT AUTO_INCREMENT PRIMARY KEY COMMENT 'Identificador único del cliente',
  first_name VARCHAR(100) NOT NULL COMMENT 'Nombre del cliente',
  last_name VARCHAR(100) NOT NULL COMMENT 'Apellido del cliente',
  email VARCHAR(100) UNIQUE COMMENT 'Correo electrónico del cliente',
  phone VARCHAR(20) COMMENT 'Número de teléfono del cliente',
  address TEXT COMMENT 'Dirección completa del cliente',
  city VARCHAR(100) COMMENT 'Ciudad del cliente',
  postal_code VARCHAR(20) COMMENT 'Código postal',
  is_active BOOLEAN NOT NULL DEFAULT TRUE COMMENT 'Indica si el cliente está activo',
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP COMMENT 'Fecha y hora de creación del registro',
  updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT 'Fecha y hora de última actualización',

  INDEX idx_email (email),
  INDEX idx_phone (phone),
  INDEX idx_is_active (is_active),
  INDEX idx_full_name (first_name, last_name)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='Tabla de clientes';

-- =====================================================
-- Tabla: Ventas (Sales)
-- Almacena información de las ventas realizadas
-- =====================================================
CREATE TABLE IF NOT EXISTS sales (
  id INT AUTO_INCREMENT PRIMARY KEY COMMENT 'Identificador único de la venta',
  customer_id INT COMMENT 'ID del cliente que realizó la compra (NULL para ventas sin cliente registrado)',
  user_id INT NOT NULL COMMENT 'ID del usuario que realizó la venta',
  sale_date TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT 'Fecha y hora de la venta',
  subtotal DECIMAL(10, 2) NOT NULL DEFAULT 0.00 COMMENT 'Subtotal de la venta (sin impuestos)',
  tax DECIMAL(10, 2) NOT NULL DEFAULT 0.00 COMMENT 'Impuestos aplicados',
  total DECIMAL(10, 2) NOT NULL DEFAULT 0.00 COMMENT 'Total de la venta (subtotal + impuestos)',
  status ENUM('pending', 'completed', 'cancelled', 'refunded') NOT NULL DEFAULT 'completed' COMMENT 'Estado de la venta',
  notes TEXT COMMENT 'Notas adicionales sobre la venta',
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP COMMENT 'Fecha y hora de creación del registro',
  updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT 'Fecha y hora de última actualización',

  FOREIGN KEY (customer_id) REFERENCES customers(id) ON DELETE SET NULL ON UPDATE CASCADE,
  FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE RESTRICT ON UPDATE CASCADE,
  INDEX idx_customer_id (customer_id),
  INDEX idx_user_id (user_id),
  INDEX idx_sale_date (sale_date),
  INDEX idx_status (status),
  INDEX idx_total (total)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='Tabla de ventas';

-- =====================================================
-- Tabla: Detalles de Venta (Sale Details)
-- Almacena los productos incluidos en cada venta
-- =====================================================
CREATE TABLE IF NOT EXISTS sale_details (
  id INT AUTO_INCREMENT PRIMARY KEY COMMENT 'Identificador único del detalle',
  sale_id INT NOT NULL COMMENT 'ID de la venta a la que pertenece',
  product_id INT NOT NULL COMMENT 'ID del producto vendido',
  quantity INT NOT NULL DEFAULT 1 COMMENT 'Cantidad de productos vendidos',
  unit_price DECIMAL(10, 2) NOT NULL COMMENT 'Precio unitario al momento de la venta',
  subtotal DECIMAL(10, 2) NOT NULL COMMENT 'Subtotal del detalle (quantity * unit_price)',
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP COMMENT 'Fecha y hora de creación del registro',

  FOREIGN KEY (sale_id) REFERENCES sales(id) ON DELETE CASCADE ON UPDATE CASCADE,
  FOREIGN KEY (product_id) REFERENCES products(id) ON DELETE RESTRICT ON UPDATE CASCADE,
  INDEX idx_sale_id (sale_id),
  INDEX idx_product_id (product_id),
  UNIQUE KEY unique_sale_product (sale_id, product_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='Tabla de detalles de venta (productos por venta)';

-- =====================================================
-- Fin del script
-- =====================================================
