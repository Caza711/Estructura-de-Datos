#include <iostream>
using namespace std;

class Persona {
public:
    string nombre;

    void saludar() {
        cout << "Hola, soy " << nombre << endl;
    }
};

class Estudiante : public Persona {
public:
    string carrera;

    void mostrarCarrera() {
        cout << "Carrera: " << carrera << endl;
    }
};

int main() {
    Estudiante e1;
    e1.nombre = "luis";
    e1.carrera = "Software";

    e1.saludar();
    e1.mostrarCarrera();

    return 0;
}
