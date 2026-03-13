#include <iostream>
#include <string>

using namespace std;

// Clase Base: Usamos una clase abstracta porque un "Vehiculo" general no existe solo
class Vehiculo {
protected:
    string marca;
    string modelo;

public:
    // Constructor para inicializar los atributos base
    Vehiculo(string _marca, string _modelo) {
        marca = _marca;
        modelo = _modelo;
    }

    // Metodo virtual para mostrar info (se puede heredar)
    virtual void mostrarInfo() {
        cout << "Marca: " << marca << " | Modelo: " << modelo << endl;
    }

    // Metodo virtual puro: obliga a las hijas a implementar su propio encender()
    virtual void encender() = 0; 
};

// Clase Hija 1: Hereda de Vehiculo
class Auto : public Vehiculo {
private:
    int numPuertas;

public:
    // Constructor que llama al constructor del padre (Vehiculo)
    Auto(string _marca, string _modelo, int _puertas) : Vehiculo(_marca, _modelo) {
        numPuertas = _puertas;
    }

    // Implementacion especifica del polimorfismo para Auto
    void encender() override {
        cout << "Encendiendo auto " << marca << ": Sistema electrico verificado." << endl;
    }

    void mostrarInfo() override {
        Vehiculo::mostrarInfo(); // Llama a la funcion del padre para no repetir codigo
        cout << "Puertas: " << numPuertas << endl;
    }
};

// Clase Hija 2: Hereda de Vehiculo
class Moto : public Vehiculo {
private:
    int cilindraje;

public:
    Moto(string _marca, string _modelo, int _cc) : Vehiculo(_marca, _modelo) {
        cilindraje = _cc;
    }

    // Implementacion especifica del polimorfismo para Moto
    void encender() override {
        cout << "Encendiendo moto " << marca << ": Inyeccion de combustible activa." << endl;
    }

    void mostrarInfo() override {
        Vehiculo::mostrarInfo();
        cout << "Cilindraje: " << cilindraje << "cc" << endl;
    }
};

int main() {
    // Aplicando polimorfismo con punteros
    // Creamos objetos de las clases hijas
    Auto* miAuto = new Auto("Chevrolet", "Sail", 4);
    Moto* miMoto = new Moto("Yamaha", "R1", 1000);

    // Los manejamos a traves de la clase base
    Vehiculo* v1 = miAuto;
    Vehiculo* v2 = miMoto;

    cout << "--- PRUEBA DE AUTOS ---" << endl;
    v1->mostrarInfo();
    v1->encender();

    cout << "\n--- PRUEBA DE MOTOS ---" << endl;
    v2->mostrarInfo();
    v2->encender();

    // Liberacion de memoria (importante en Software)
    delete miAuto;
    delete miMoto;

    return 0;
}
