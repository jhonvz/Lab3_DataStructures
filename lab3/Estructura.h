#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>

using namespace std;

struct Persona {
    string nombre;
    string dpi;
    string direccion;
    string fecha_nacimiento;
    unordered_map<int, string> compania;
};

class SistemaPersonas {
private:
    unordered_map<string, Persona> personas;
    unordered_map<string, vector<string>> indice_nombres;

public:
    void agregarPersona(const string& dpi, const string& nombre, const string& direccion, const string& fecha_nacimiento, unordered_map<int, string> compania);
    vector<Persona> buscarPorNombre(const string& nombre);
    Persona* buscarPorDPI(const string& dpi);
    void editarPersona(const string& dpi, const string& nuevo_nombre, const string& nueva_direccion, const string& nueva_fecha_nacimiento, unordered_map<int, string> nueva_compania);
    void eliminarPersona(const string& dpi);

};