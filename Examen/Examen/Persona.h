#pragma once
#include <iostream>
#include <string>

using namespace std;

class Persona {
protected:
    int    id;
    string nombres;
    string apellidos;
    string direccion;
    string telefono;
    string fecha_nacimiento;

public:
    Persona() : id(0) {}
    Persona(int id, const string& nombres, const string& apellidos,
        const string& direccion, const string& telefono,
        const string& fecha_nacimiento)
        : id(id), nombres(nombres), apellidos(apellidos),
        direccion(direccion), telefono(telefono),
        fecha_nacimiento(fecha_nacimiento) {
    }

    virtual ~Persona() {}

    virtual void crear() = 0;
    virtual void leer() = 0;
    virtual void actualizar() = 0;
    virtual void borrar() = 0;

    int getId() const { return id; }
    void setId(int v) { id = v; }
};
