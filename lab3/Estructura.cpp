#include "Estructura.h"



void SistemaPersonas::agregarPersona(const string& dpi, const string& nombre, const string& direccion, const string& fecha_nacimiento, unordered_map<int, string> compania) {
    Persona persona = { nombre,dpi, direccion, fecha_nacimiento, compania };
    personas[dpi] = persona;
    indice_nombres[nombre].push_back(dpi);
}
vector<Persona> SistemaPersonas::buscarPorNombre(const string& nombre) {
    vector<Persona> resultados;
    if (indice_nombres.find(nombre) != indice_nombres.end()) {
        for (const auto& dpi : indice_nombres[nombre]) {
            resultados.push_back(personas[dpi]);
        }
    }
    return resultados;
}
Persona* SistemaPersonas::buscarPorDPI(const string& dpi) {
    auto it = personas.find(dpi);
    if (it != personas.end()) {
        return &(it->second);
    }
    return nullptr;
}
void SistemaPersonas::editarPersona(const string& dpi, const string& nuevo_nombre, const string& nueva_direccion, const string& nueva_fecha_nacimiento, unordered_map<int, string> nueva_compania) {
    if (personas.find(dpi) != personas.end()) {
        personas[dpi].fecha_nacimiento = nueva_fecha_nacimiento;
        personas[dpi].direccion = nueva_direccion;
        personas[dpi].compania = nueva_compania;
    }
}

void SistemaPersonas::eliminarPersona(const string& dpi) {
    if (personas.find(dpi) != personas.end()) {
        string nombre = personas[dpi].nombre;
        auto& lista_dpi = indice_nombres[nombre];
        lista_dpi.erase(remove(lista_dpi.begin(), lista_dpi.end(), dpi), lista_dpi.end());
        if (lista_dpi.empty()) {
            indice_nombres.erase(nombre);
        }
        personas.erase(dpi);
    }
}