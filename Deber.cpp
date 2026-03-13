#include <iostream>
#include <vector>
#include <string>
#include <iomanip> // Para darle un formato bonito a la tabla al imprimir

using namespace std;

// Definimos la estructura del paciente. Esto es mejor que vectores paralelos 
// porque mantenemos toda la info de una persona en un solo 'bloque' de memoria.
struct Paciente {
    string cedula;
    string nombreCompleto;
    int edad;
    string diagnostico;
    string estado; // Puede ser: "Atendido", "En tratamiento", "Derivado"
};

// --- PROTOTIPOS DE FUNCIONES ---
// Pasamos el vector por referencia (&) en las funciones que modifican los datos
// para no crear copias innecesarias en memoria y alterar la lista original.
void mostrarMenu();
void registrarPaciente(vector<Paciente>& lista);
void mostrarRegistros(const vector<Paciente>& lista); // const porque solo vamos a leer
void buscarPaciente(const vector<Paciente>& lista);
void modificarPaciente(vector<Paciente>& lista);
void eliminarPaciente(vector<Paciente>& lista);
void generarReporte(const vector<Paciente>& lista);

int main() {
    // Inicializamos el vector con los 10 registros obligatorios
    // Quemamos estos datos iniciales para no arrancar con el sistema vacío
    vector<Paciente> pacientes = {
        {"1728394012", "Carlos Ramirez", 45, "Hipertension", "Atendido"},
        {"1802938475", "Maria Fernanda Gomez", 28, "Migraña severa", "En tratamiento"},
        {"0918273645", "Luis Tipan", 60, "Diabetes Tipo 2", "Atendido"},
        {"1711223344", "Ana Lucia Torres", 35, "Infeccion respiratoria", "Atendido"},
        {"1822334455", "Pedro Pablo Leon", 50, "Traumatismo leve", "Derivado"},
        {"0922334455", "Sofia Castro", 22, "Gastroenteritis", "Atendido"},
        {"1733445566", "Jorge Naranjo", 71, "Arritmia cardiaca", "En tratamiento"},
        {"1833445566", "Elena Viteri", 19, "Esguince de tobillo", "Atendido"},
        {"0933445566", "Ricardo Mendez", 40, "Ansiedad", "Derivado"},
        {"1744556677", "Carmen Salinas", 55, "Control general", "Atendido"}
    };

    int opcion;

    do {
        mostrarMenu();
        cin >> opcion;
        cin.ignore(); // Limpiamos el buffer del teclado para que el getline de después no se salte

        switch (opcion) {
            case 1:
                registrarPaciente(pacientes);
                break;
            case 2:
                mostrarRegistros(pacientes);
                break;
            case 3:
                buscarPaciente(pacientes);
                break;
            case 4:
                modificarPaciente(pacientes);
                break;
            case 5:
                eliminarPaciente(pacientes);
                break;
            case 6:
                generarReporte(pacientes);
                break;
            case 7:
                cout << "\nSaliendo del sistema de gestion medica. ¡Hasta pronto!\n";
                break;
            default:
                cout << "\n[!] Opcion no valida. Intente de nuevo.\n";
        }
    } while (opcion != 7);

    return 0;
}

// --- IMPLEMENTACIÓN DE FUNCIONES ---

void mostrarMenu() {
    cout << "\n=========================================\n";
    cout << "   SISTEMA DE REGISTRO DE PACIENTES\n";
    cout << "=========================================\n";
    cout << "1. Registrar nuevo paciente\n";
    cout << "2. Mostrar todos los registros\n";
    cout << "3. Buscar paciente por cedula\n";
    cout << "4. Modificar registro de un paciente\n";
    cout << "5. Eliminar un registro\n";
    cout << "6. Generar reporte final\n";
    cout << "7. Salir\n";
    cout << "Ingrese una opcion: ";
}

void registrarPaciente(vector<Paciente>& lista) {
    Paciente nuevoP; // Creamos una variable temporal de tipo Paciente

    cout << "\n--- REGISTRO DE NUEVO PACIENTE ---\n";
    cout << "Cedula: ";
    getline(cin, nuevoP.cedula);
    cout << "Nombre Completo: ";
    getline(cin, nuevoP.nombreCompleto);
    cout << "Edad: ";
    cin >> nuevoP.edad;
    cin.ignore(); // Siempre limpiar buffer despues de un cin si luego hay un getline
    cout << "Diagnostico principal: ";
    getline(cin, nuevoP.diagnostico);
    cout << "Estado (Atendido / En tratamiento / Derivado): ";
    getline(cin, nuevoP.estado);

    // Añadimos el nuevo paciente al final del vector dinámico
    lista.push_back(nuevoP);
    cout << "[OK] Paciente registrado con exito.\n";
}

void mostrarRegistros(const vector<Paciente>& lista) {
    if (lista.empty()) {
        cout << "\n[!] No hay pacientes registrados.\n";
        return;
    }

    cout << "\n--- LISTA DE PACIENTES REGISTRADOS ---\n";
    // Imprimimos una cabecera con formato usando setw para que quede alineado como tabla
    cout << left << setw(15) << "CEDULA" << setw(25) << "NOMBRE" << setw(6) << "EDAD" 
         << setw(25) << "DIAGNOSTICO" << setw(15) << "ESTADO" << "\n";
    cout << "--------------------------------------------------------------------------------------\n";

    // Recorremos el vector con un for-each (es mas limpio que usar indices si solo vamos a leer)
    for (const auto& p : lista) {
        cout << left << setw(15) << p.cedula << setw(25) << p.nombreCompleto << setw(6) << p.edad 
             << setw(25) << p.diagnostico << setw(15) << p.estado << "\n";
    }
}

void buscarPaciente(const vector<Paciente>& lista) {
    string criterioCedula;
    cout << "\n--- BUSQUEDA DE PACIENTE ---\n";
    cout << "Ingrese el numero de cedula a buscar: ";
    getline(cin, criterioCedula);

    bool encontrado = false;
    // Búsqueda lineal simple. Ideal porque los datos no están necesariamente ordenados.
    for (const auto& p : lista) {
        if (p.cedula == criterioCedula) {
            cout << "\n[PACIENTE ENCONTRADO]\n";
            cout << "Nombre: " << p.nombreCompleto << "\n";
            cout << "Edad: " << p.edad << "\n";
            cout << "Diagnostico: " << p.diagnostico << "\n";
            cout << "Estado: " << p.estado << "\n";
            encontrado = true;
            break; // Salimos del for apenas lo encontramos por eficiencia
        }
    }

    if (!encontrado) {
        cout << "[!] No se encontro ningun paciente con la cedula: " << criterioCedula << "\n";
    }
}

void modificarPaciente(vector<Paciente>& lista) {
    string criterioCedula;
    cout << "\n--- MODIFICAR REGISTRO ---\n";
    cout << "Ingrese la cedula del paciente a modificar: ";
    getline(cin, criterioCedula);

    // Usamos un for normal con índice porque necesitamos modificar el objeto original en esa posición
    for (size_t i = 0; i < lista.size(); i++) {
        if (lista[i].cedula == criterioCedula) {
            cout << "\nPaciente encontrado: " << lista[i].nombreCompleto << "\n";
            cout << "Ingrese el nuevo diagnostico (Actual: " << lista[i].diagnostico << "): ";
            getline(cin, lista[i].diagnostico);
            cout << "Ingrese el nuevo estado (Actual: " << lista[i].estado << "): ";
            getline(cin, lista[i].estado);
            
            cout << "[OK] Registro actualizado correctamente.\n";
            return; // Terminamos la funcion aqui
        }
    }
    cout << "[!] Paciente no encontrado.\n";
}

void eliminarPaciente(vector<Paciente>& lista) {
    string criterioCedula;
    cout << "\n--- ELIMINAR REGISTRO ---\n";
    cout << "Ingrese la cedula del paciente a eliminar: ";
    getline(cin, criterioCedula);

    for (size_t i = 0; i < lista.size(); i++) {
        if (lista[i].cedula == criterioCedula) {
            // Usamos el metodo erase() del vector. Requiere un iterador, por eso sumamos 'i' a begin()
            lista.erase(lista.begin() + i);
            cout << "[OK] Paciente eliminado del sistema.\n";
            return;
        }
    }
    cout << "[!] Paciente no encontrado.\n";
}

void generarReporte(const vector<Paciente>& lista) {
    if (lista.empty()) {
        cout << "\n[!] No hay datos para generar el reporte.\n";
        return;
    }

    // Variables para las estadísticas del reporte
    int totalAtendidos = 0, totalTratamiento = 0, totalDerivados = 0;
    int sumaEdades = 0;

    for (const auto& p : lista) {
        sumaEdades += p.edad;
        if (p.estado == "Atendido") totalAtendidos++;
        else if (p.estado == "En tratamiento") totalTratamiento++;
        else if (p.estado == "Derivado") totalDerivados++;
    }

    double promedioEdad = (double)sumaEdades / lista.size();

    cout << "\n=========================================\n";
    cout << "         REPORTE FINAL DEL SISTEMA\n";
    cout << "=========================================\n";
    cout << "Total de pacientes en el sistema: " << lista.size() << "\n";
    cout << "Edad promedio de los pacientes: " << fixed << setprecision(1) << promedioEdad << " años\n";
    cout << "\n--- Desglose por Estado ---\n";
    cout << "> Atendidos y dados de alta: " << totalAtendidos << "\n";
    cout << "> Actualmente en tratamiento: " << totalTratamiento << "\n";
    cout << "> Derivados a otras areas: " << totalDerivados << "\n";
    cout << "=========================================\n";
}