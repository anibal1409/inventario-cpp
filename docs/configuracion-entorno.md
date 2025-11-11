# Configuración de variables de entorno

La aplicación utiliza un archivo `.env` en la raíz del proyecto para cargar las credenciales de base de datos al iniciar la interfaz.

## Pasos

1. Copia el archivo `.env.example` como `.env`.
2. Ajusta los valores según tu entorno local.

```
DB_HOST=localhost
DB_USER=root
DB_PASSWORD=Root1234
DB_NAME=estructura
DB_PORT=3306
```

El archivo `.env` se ignora en control de versiones (`.gitignore`).
