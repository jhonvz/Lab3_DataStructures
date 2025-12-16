#include<string>
#include <string>
#include <unordered_map>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct node {
    char simbolo;
    int frecuencia;
    node* izq, * der;
};


struct comp {
    bool operator ()(node* i, node* d) {
        return i->frecuencia > d->frecuencia;
    }
};

node* getNode(char simbolo, int frecuencia, node* izq, node* der);
void encode(node* raiz, string str, unordered_map<char, string>& codigoHuffman);
void decode(node* raiz, int& index, string str);
void crearArbol(string text);