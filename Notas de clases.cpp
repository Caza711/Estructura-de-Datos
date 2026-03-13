#include <iostream>
using namespace std;

class Nodo {
public:
    int dato;
    Nodo* siguiente;

    Nodo(int valor) {
        dato = valor;
        siguiente = NULL;
    }
};

int main() {
    Nodo* primero = new Nodo(10);
    Nodo* segundo = new Nodo(20);

    primero->siguiente = segundo;

    cout << primero->dato << endl;
    cout << primero->siguiente->dato << endl;

    return 0;
}
            
            
            
            
                           
    
