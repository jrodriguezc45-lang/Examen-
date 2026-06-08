-- 1. Crear y activar la base de datos oficial
CREATE DATABASE IF NOT EXISTS db_examen;
USE db_examen;

-- 2. Tabla Maestro: Persona (Recibe los datos base heredados)
CREATE TABLE IF NOT EXISTS persona (
    id_persona INT AUTO_INCREMENT PRIMARY KEY,
    nombres VARCHAR(100) NOT NULL,
    apellidos VARCHAR(100) NOT NULL,
    direccion VARCHAR(250),
    telefono VARCHAR(20),
    fecha_nacimiento DATE
);

-- 3. Tabla Hija: Catedratico (Conectada perfectamente a Persona por ID)
CREATE TABLE IF NOT EXISTS catedratico (
    id_catedratico INT AUTO_INCREMENT PRIMARY KEY,
    nit VARCHAR(15) NOT NULL,
    salario DECIMAL(10,2) NOT NULL,
    university VARCHAR(150) NOT NULL, -- Mapeo idéntico con 'Catedratico.h'
    activo TINYINT(1) DEFAULT 1,
    id_persona INT,
    FOREIGN KEY (id_persona) REFERENCES persona(id_persona) ON DELETE CASCADE
);
