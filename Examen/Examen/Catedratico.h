#pragma once
#define _HAS_STD_BYTE 0
#include "Persona.h"
#include "C:\\Program Files\\MySQL\\MySQL Server 8.0\\include\\mysql.h"
#include <stdexcept>
#include <string>
#include <iostream>

using namespace std;

inline bool validarSoloDigitos(const string& cadena) {
    if (cadena.empty()) return false;
    for (char caracter : cadena) { if (!isdigit(caracter)) return false; }
    return true;
}

class Catedratico : public Persona {
private:
    string nit;
    float  salario;
    string universidad;
    bool   activo;
    MYSQL* conn;

    void inicializarConexion() {
        conn = mysql_init(0);
        conn = mysql_real_connect(conn, "localhost", "examen", "0000", "db_examen", 3306, NULL, 0);
    }

    void ejecutarQuery(const string& sql) {
        if (!conn) inicializarConexion();
        mysql_query(conn, sql.c_str());
    }

public:
    Catedratico() : Persona(), salario(0.0f), activo(true) {
        inicializarConexion();
    }

    Catedratico(int id, const string& nombres, const string& apellidos,
        const string& direccion, const string& telefono,
        const string& fecha_nacimiento, const string& nit,
        float salario, const string& universidad, bool activo)
        : Persona(id, nombres, apellidos, direccion, telefono, fecha_nacimiento),
        nit(nit), salario(salario), universidad(universidad), activo(activo) {
        inicializarConexion();
    }

    string getNit()         const { return nit; }
    float  getSalario()     const { return salario; }
    string getUniversidad() const { return universidad; }
    bool   getActivo()      const { return activo; }

    void setNit(const string& v) { nit = v; }
    void setSalario(float v) { salario = v; }
    void setUniversidad(const string& v) { universidad = v; }
    void setActivo(bool v) { activo = v; }

    void crear() override {
        cout << "\n========================================\n";
        cout << "     FORMULARIO DE NUEVO CATEDRATICO    \n";
        cout << "========================================\n";

        cout << "Nombres         : "; getline(cin, nombres);
        cout << "Apellidos       : "; getline(cin, apellidos);
        cout << "Direccion       : "; getline(cin, direccion);

        while (true) {
            cout << "Telefono        : "; getline(cin, telefono);
            if (!validarSoloDigitos(telefono)) cout << "[ERROR] Use solo numeros.\n";
            else break;
        }

        cout << "Fecha nacimiento (YYYY-MM-DD): "; getline(cin, fecha_nacimiento);

        while (true) {
            cout << "NIT             : "; getline(cin, nit);
            if (!validarSoloDigitos(nit)) cout << "[ERROR] Use solo numeros.\n";
            else break;
        }

        while (true) {
            cout << "Salario (Q)     : "; cin >> salario;
            if (cin.fail()) {
                cout << "[ERROR] Use solo numeros.\n";
                cin.clear(); cin.ignore(10000, '\n');
            }
            else { cin.ignore(); break; }
        }

        cout << "Universidad     : "; getline(cin, universidad);

        char op;
        cout << "Activo (s/n)    : "; cin >> op; cin.ignore();
        activo = (op == 's' || op == 'S');

        if (!conn) {
            cout << "[CRITICO] No hay conexion activa a MySQL.\n";
            return;
        }

        // Mapeo exacto con las columnas de tu tabla 'persona'
        string sqlPersona = "INSERT INTO persona (nombres, apellidos, direccion, telefono, fecha_nacimiento) VALUES ('"
            + nombres + "','" + apellidos + "','" + direccion + "','" + telefono + "','" + fecha_nacimiento + "')";

        if (mysql_query(conn, sqlPersona.c_str()) == 0) {
            int idPersonaGenerada = (int)mysql_insert_id(conn);

            // Mapeo exacto con las columnas de tu tabla 'catedratico' (Cambiado a 'university' como tu script de Workbench)
            string sqlCatedratico = "INSERT INTO catedratico (nit, salario, university, activo, id_persona) VALUES ('"
                + nit + "', " + to_string(salario) + ", '" + universidad + "', "
                + to_string(activo ? 1 : 0) + ", " + to_string(idPersonaGenerada) + ")";

            if (mysql_query(conn, sqlCatedratico.c_str()) == 0) {
                id = (int)mysql_insert_id(conn);
                cout << "\n[OK] ¡Guardado exitosamente en la Base de Datos!\n";
            }
            else {
                cout << "\n[FALLO EN TABLA CATEDRATICO]: " << mysql_error(conn) << "\n";
            }
        }
        else {
            cout << "\n[FALLO EN TABLA PERSONA]: " << mysql_error(conn) << "\n";
        }
    }

    void leer() override {
        string query = "SELECT c.id_catedratico, p.nombres, p.apellidos, p.direccion, p.telefono, p.fecha_nacimiento, c.nit, c.salario, c.university, c.activo "
            "FROM catedratico c INNER JOIN persona p ON c.id_persona = p.id_persona";
        ejecutarQuery(query);

        MYSQL_RES* res = mysql_store_result(conn);
        if (!res) return;

        MYSQL_ROW row;
        cout << "\n=== LISTA DE CATEDRATICOS DESDE MYSQL ===\n";
        bool hay = false;
        while ((row = mysql_fetch_row(res))) {
            hay = true;
            cout << "--------------------------------------------\n"
                << "  ID          : " << row[0] << "\n"
                << "  Nombres     : " << row[1] << " " << row[2] << "\n"
                << "  Direccion   : " << row[3] << "\n"
                << "  Telefono    : " << row[4] << "\n"
                << "  Nacimiento  : " << row[5] << "\n"
                << "  NIT         : " << row[6] << "\n"
                << "  Salario     : Q" << row[7] << "\n"
                << "  Universidad : " << row[8] << "\n"
                << "  Activo      : " << (string(row[9]) == "1" ? "Si" : "No") << "\n";
        }
        if (!hay) cout << "  (Sin registros en la base de datos)\n";
        mysql_free_result(res);
    }

    void actualizar() override {
        string checkSql = "SELECT id_persona FROM catedratico WHERE id_catedratico = " + to_string(id);
        if (mysql_query(conn, checkSql.c_str()) != 0) return;
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row = mysql_fetch_row(res);

        if (!row) {
            cout << ">> ID no encontrado.\n";
            mysql_free_result(res);
            return;
        }
        int idPersonaAsociada = stoi(row[0]);
        mysql_free_result(res);

        cout << "Nuevo telefono   : "; getline(cin, telefono);
        cout << "Nueva direccion  : "; getline(cin, direccion);

        while (true) {
            cout << "Nuevo salario    : "; cin >> salario;
            if (cin.fail()) {
                cout << "[ERROR] Ingrese solo numeros.\n";
                cin.clear(); cin.ignore(10000, '\n');
            }
            else { cin.ignore(); break; }
        }

        string sqlP = "UPDATE persona SET telefono='" + telefono + "', direccion='" + direccion + "' WHERE id_persona=" + to_string(idPersonaAsociada);
        string sqlC = "UPDATE catedratico SET salario=" + to_string(salario) + " WHERE id_catedratico=" + to_string(id);

        mysql_query(conn, sqlP.c_str());
        mysql_query(conn, sqlC.c_str());
        cout << ">> Registro actualizado con éxito.\n";
    }

    void borrar() override {
        string checkSql = "SELECT id_persona FROM catedratico WHERE id_catedratico = " + to_string(id);
        if (mysql_query(conn, checkSql.c_str()) != 0) return;
        MYSQL_RES* res = mysql_store_result(conn);
        MYSQL_ROW row = mysql_fetch_row(res);

        if (!row) {
            cout << ">> ID no encontrado.\n";
            mysql_free_result(res);
            return;
        }
        int idPersonaAsociada = stoi(row[0]);
        mysql_free_result(res);

        string sql = "DELETE FROM persona WHERE id_persona = " + to_string(idPersonaAsociada);
        mysql_query(conn, sql.c_str());
        cout << ">> Registro eliminado permanentemente.\n";
    }
};
