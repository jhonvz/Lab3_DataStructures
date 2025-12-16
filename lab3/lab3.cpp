#include <iostream>
#include <filesystem>
#include <string>
#include <sstream>
#include <fstream>
#include "Lz78.h"
#include "Huffman.h"
#include "Estructura.h"


using namespace std;
namespace fs = filesystem;
#define NOMBRE_ARCHIVO "lab3.csv"
string rootRecom = "D:/code/lab3/lab3/inputs", rootCompress = "D:/code/lab3/lab3/compressed", rootDecompress= "D:/code/lab3/lab3/decompressed",
choiseComp = "compresed", choiseDec="decompresed";

void WriteFile(string root, string choice, string dpi, int NoFile, string text) {
    string nombreArchivo = "";
    nombreArchivo = choice+"-" + dpi + "-" + to_string(NoFile) + ".txt";
    string rutaArchivo = root + "/" + nombreArchivo;
    ofstream archivo(rutaArchivo);
    archivo <<text;
    archivo.close();
}


int main() {

    SistemaPersonas sistema;
    ifstream archivo(NOMBRE_ARCHIVO);
    string linea;
    char delimitador = ',';
    char opcion = ';';
    char desc = ':';
    char info = '"';
    char comp = '[';
    char compf = ']';

    while (getline(archivo, linea))
    {
        stringstream stream(linea);
        string accion, nombre, dpi, letras, fnacimiento, direccion, compamias;
        getline(stream, accion, opcion);
        getline(stream, letras, desc);
        getline(stream, letras, info);
        getline(stream, nombre, info);
        getline(stream, letras, desc);
        getline(stream, letras, info);
        getline(stream, dpi, info);
        getline(stream, letras, desc);
        getline(stream, letras, info);
        getline(stream, fnacimiento, info);
        getline(stream, letras, desc);
        getline(stream, letras, info);
        getline(stream, direccion, info);
        unordered_map<int, string> compamia;
        int indice = 1;
        getline(stream, letras, desc);
        getline(stream, letras, info);
        while (getline(stream, compamias, info)) {
            compamia[indice] = { compamias };
            indice += indice;
            getline(stream, letras, info);
        };
        if (accion == "INSERT") {
            sistema.agregarPersona(dpi, nombre, direccion, fnacimiento, compamia);
        }
        else if (accion == "PATCH") {
            sistema.editarPersona(dpi, nombre, direccion, fnacimiento, compamia);
        }
        else if (accion == "DELETE") {
            sistema.eliminarPersona(dpi);
        }
    }
menu:
    system("cls");
    string buscar = "";
    string axo;
    auto resultados = sistema.buscarPorNombre(buscar);
    int seleccion = 0;
    cout << "=======MENU=======" << endl;
    cout << "1.buscar por nombre" << endl;
    cout << "2.buscar por dpi" << endl;
    cout << "3.salir\n" << endl;
    cout << "ingrese el numero de la opcion que desea elegir:" << endl;
    cin >> seleccion;
    system("cls");
    switch (seleccion)
    {
    case 3:
        return 0;
        break;
    case 1:
        cout << "ingrese el nombre" << endl;
        cin >> axo;
        resultados = sistema.buscarPorNombre(axo);
        for (const auto& p : resultados) {
            cout << "Encontrado: " << p.nombre << ", " << p.dpi << ", " << p.direccion << ", " << p.fecha_nacimiento << endl;
        }
        system("pause");
        goto menu;
        break;
    case 2:
        cout << "ingrese el dpi" << endl;
        cin >> buscar;
        cout << endl;
        Persona* pers = sistema.buscarPorDPI(buscar);
        if (pers) {
            cout << "---DPI encontrado--" << endl;
            cout << "nombre: " << pers->nombre << endl;
            cout << "dpi: " << pers->dpi << endl;
            cout << "direccion: " << pers->direccion << endl;
            cout << "fecha de nacimiento: " << pers->fecha_nacimiento << endl;
            cout << "-----companias-----" << endl;
            for (const auto& par : pers->compania) {
                cout << par.second << endl;
            }
        }
        cout << endl;
        cout << "presione cualquier tecla para comprimir y descomprimir las cartas de " + pers->nombre << endl;
        cin.ignore(); cin.get(); system("cls");
        string dpifile = pers->dpi; 
        int fileCount = 1;
            for (const auto& entry : fs::directory_iterator(rootRecom)) {
                if (entry.is_regular_file()) { 
                       string nombre_archivo = entry.path().filename().string();
                    if (nombre_archivo.find(dpifile) != string::npos) {
                        cout << "Carta encontrada y comprimida: " << nombre_archivo <<endl;
                        nombre_archivo = rootRecom + "/" + nombre_archivo;
                        ifstream file(nombre_archivo);
                        stringstream buffer;
                        buffer << file.rdbuf();
                        file.close(); 
                        string text = buffer.str();
                        string textCompress = "";
                        string compressed = compressLZSS(text);           
                        textCompress = compressed;                          
                       WriteFile(rootCompress, choiseComp, pers->dpi, fileCount, textCompress);
                       string decompressed = decompressLZSS(compressed);
                       WriteFile(rootDecompress, choiseDec, pers->dpi, fileCount, decompressed);
                       fileCount = fileCount+1;
                    }
                }
            }
        cout << endl;      
        system("pause");
        goto menu;
        break;
    }
    archivo.close();
    return 0;
}