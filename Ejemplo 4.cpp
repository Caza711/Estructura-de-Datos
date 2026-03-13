#include <iostream>
#include <string>

using namespace std;

// Definicion de la clase Libro
class Libro {
public:
    // Atributos de la clase
    string titulo;
    string autor;
    int anioPublicacion;

    // Metodo para mostrar la informacion en consola
    void mostrarDetalles() {
        cout << "--- Datos del Libro ---" << endl;
        cout << "Titulo: " << titulo << endl;
        cout << "Autor: " << autor << endl;
        cout << "Anio: " << anioPublicacion << endl;
    }
};

int main() {
    // Instanciamos el objeto libro1
    Libro libro1;

    // Asignacion de valores a los atributos
    libro1.titulo = "El resplandor";
    libro1.autor = "Stephen King";
    libro1.anioPublicacion = 1977;

    // Llamada al metodo para verificar que los datos se guardaron bien
    libro1.mostrarDetalles();

    return 0; // Finaliza la ejecucion correctamente
}
