#include "Huffman.h"

string asd, buscarobj;

node* getNode(char simbolo, int frecuencia, node* izq, node* der) {
    node* nodo = new node();
    nodo->simbolo = simbolo;
    nodo->frecuencia = frecuencia;
    nodo->izq = izq;
    nodo->der = der;

    return nodo;
}

void encode(node* raiz, string str, unordered_map<char, string>& codigoHuffman) {
    if (raiz == nullptr)
        return;
    if (!raiz->izq && !raiz->der) {
        codigoHuffman[raiz->simbolo] = str;
    }
    encode(raiz->izq, str + "0", codigoHuffman);
    encode(raiz->der, str + "1", codigoHuffman);
}

void decode(node* raiz, int& index, string str) {
    if (raiz == nullptr) {
        return;
    }
    if (!raiz->izq && !raiz->der) {

        asd = asd + raiz->simbolo;
        if (raiz->simbolo == '.') {
            buscarobj = asd;
        }
        cout << raiz->simbolo;
        return;
    }
    index++;
    if (str[index] == '0')
        decode(raiz->izq, index, str);
    else
        decode(raiz->der, index, str);
}

void crearArbol(string text) {
    unordered_map<char, int>frecuencia;
    for (char simbolo : text) {
        frecuencia[simbolo]++;
    }
    priority_queue<node*, vector<node*>, comp> pq;
    for (auto pair : frecuencia) {
        pq.push(getNode(pair.first, pair.second, nullptr, nullptr));
    }

    while (pq.size() != 1) {
        node* izq = pq.top(); pq.pop();
        node* der = pq.top(); pq.pop();
        int sum = izq->frecuencia + der->frecuencia;
        pq.push(getNode('\0', sum, izq, der));
    }

    node* raiz = pq.top();
    unordered_map<char, string> codigoHuffman;
    encode(raiz, "", codigoHuffman);
    cout << "\nlos codigos de huffman son: \n" << '\n';
    for (auto pair : codigoHuffman) {
        cout << pair.first << " " << pair.second << '\n';
    }
    string str = "";
    for (char simbolo : text) {
        str += codigoHuffman[simbolo];
    }
    cout << "\nEl texto codificado es: \n" << str << '\n';
    int index = -1;
    cout << "\nEl texto decodificado es: \n";
    asd = "";
    while (index < (int)str.size() - 2) {
        decode(raiz, index, str);
    }

    cout << "\n\n\n";
}
