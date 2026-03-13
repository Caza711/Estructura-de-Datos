#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Estructura del paciente
struct Paciente {
    string cedula;
    string nombreCompleto;
    int edad;
    string diagnostico;
    string estado; 
};

// --- PROTOTIPOS DE FUNCIONES ---
void mostrarMenu();
string normalizarTexto(string texto);
void registrarPaciente(vector<Paciente>& lista);
void mostrarRegistros(const vector<Paciente>& lista);
void buscarPaciente(const vector<Paciente>& lista);
void modificarPaciente(vector<Paciente>& lista);
void eliminarPaciente(vector<Paciente>& lista);
void generarReporte(const vector<Paciente>& lista);

int main() {
    // 10 registros obligatorios iniciales quemados en el vector
    vector<Paciente> pacientes = {
        {"1728394012", "Carlos Ramirez", 45, "Hipertension", "Atendido"},
        {"1802938475", "Maria Fernanda Gomez", 28, "Migrania severa", "En tratamiento"},
        {"0918273645", "Luis Tipan", 60, "Diabetes Tipo 2", "Atendido"},
        {"1711223344", "Ana Lucia Torres", 35, "Infeccion respiratoria", "Atendido"},
        {"1822334455", "Pedro Pablo Leon", 50, "Traumatismo leve", "Derivado"},
        {"0922334455", "Sofia Castro", 22, "Gastroenteritis", "Atendido"},
        {"1733445566", "Jorge Naranjo", 71, "Arritmia cardiaca", "En tratamiento"},
        {"1833445566", "Elena Viteri", 19, "Esguince de tobillo", "Atendido"},
        {"0933445566", "Ricardo Mendez", 40, "Ansiedad", "Derivado"},
        {"1744556677", "Carmen Salinas", 55, "Control general", "Atendido"}
    };

    string entrada;
    int opcion = 0;

    do {
        mostrarMenu();
        getline(cin, entrada); // Leemos lo que escriba el usuario como texto

        // Intentamos convertir el texto a numero
        try {
            opcion = stoi(entrada);
        } catch (...) {
            // Si hay un error (porque metio letras o dejo vacio), asignamos 0
            opcion = 0; 
        }

        switch (opcion) {
            case 1: registrarPaciente(pacientes); break;
            case 2: mostrarRegistros(pacientes); break;
            case 3: buscarPaciente(pacientes); break;
            case 4: modificarPaciente(pacientes); break;
            case 5: eliminarPaciente(pacientes); break;
            case 6: generarReporte(pacientes); break;
            case 7: cout << "\nSaliendo del sistema de gestion medica. ¡Exitos!\n"; break;
            default: cout << "\n[!] Opcion no valida. Elija un numero del 1 al 7.\n";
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

// Función para cambiar la ñ/Ñ por ni/Ni
string normalizarTexto(string texto) {
    string enieMin = "ñ";
    string enieMay = "Ñ";
    
    size_t pos = texto.find(enieMin);
    while (pos != string::npos) {
        texto.replace(pos, enieMin.length(), "ni");
        pos = texto.find(enieMin, pos + 2); 
    }
    
    pos = texto.find(enieMay);
    while (pos != string::npos) {
        texto.replace(pos, enieMay.length(), "Ni");
        pos = texto.find(enieMay, pos + 2);
    }
    return texto;
}

void registrarPaciente(vector<Paciente>& lista) {
    Paciente nuevoP;
    string entradaEdad;

    cout << "\n--- REGISTRO DE NUEVO PACIENTE ---\n";
    cout << "Cedula: ";
    getline(cin, nuevoP.cedula);
    
    cout << "Nombre Completo: ";
    getline(cin, nuevoP.nombreCompleto);
    nuevoP.nombreCompleto = normalizarTexto(nuevoP.nombreCompleto);
    
    cout << "Edad: ";
    getline(cin, entradaEdad); // Leemos la edad como texto
    
    // Convertimos la edad a numero de forma segura
    try {
        nuevoP.edad = stoi(entradaEdad);
    } catch (...) {
        cout << "[!] Edad invalida. Se registrara como 0 por defecto.\n";
        nuevoP.edad = 0;
    }
    
    cout << "Diagnostico principal: ";
    getline(cin, nuevoP.diagnostico);
    nuevoP.diagnostico = normalizarTexto(nuevoP.diagnostico);
    
    cout << "Estado (Atendido / En tratamiento / Derivado): ";
    getline(cin, nuevoP.estado);
    nuevoP.estado = normalizarTexto(nuevoP.estado);

    lista.push_back(nuevoP);
    cout << "[OK] Paciente registrado con exito.\n";
}

void mostrarRegistros(const vector<Paciente>& lista) {
    if (lista.empty()) {
        cout << "\n[!] No hay pacientes registrados.\n";
        return;
    }

    cout << "\n--- LISTA DE PACIENTES REGISTRADOS ---\n";
    cout << left << setw(15) << "CEDULA" << setw(25) << "NOMBRE" << setw(6) << "EDAD" 
         << setw(25) << "DIAGNOSTICO" << setw(15) << "ESTADO" << "\n";
    cout << "--------------------------------------------------------------------------------------\n";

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
    for (const auto& p : lista) {
        if (p.cedula == criterioCedula) {
            cout << "\n[PACIENTE ENCONTRADO]\n";
            cout << "Nombre: " << p.nombreCompleto << "\n";
            cout << "Edad: " << p.edad << "\n";
            cout << "Diagnostico: " << p.diagnostico << "\n";
            cout << "Estado: " << p.estado << "\n";
            encontrado = true;
            break; 
        }
    }

    if (!encontrado) cout << "[!] No se encontro ningun paciente con la cedula: " << criterioCedula << "\n";
}

void modificarPaciente(vector<Paciente>& lista) {
    string criterioCedula;
    cout << "\n--- MODIFICAR REGISTRO ---\n";
    cout << "Ingrese la cedula del paciente a modificar: ";
    getline(cin, criterioCedula);

    for (size_t i = 0; i < lista.size(); i++) {
        if (lista[i].cedula == criterioCedula) {
            cout << "\nPaciente encontrado: " << lista[i].nombreCompleto << "\n";
            
            cout << "Ingrese el nuevo diagnostico (Actual: " << lista[i].diagnostico << "): ";
            string nuevoDiag;
            getline(cin, nuevoDiag);
            lista[i].diagnostico = normalizarTexto(nuevoDiag);
            
            cout << "Ingrese el nuevo estado (Actual: " << lista[i].estado << "): ";
            string nuevoEst;
            getline(cin, nuevoEst);
            lista[i].estado = normalizarTexto(nuevoEst);
            
            cout << "[OK] Registro actualizado correctamente.\n";
            return;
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

    int totalAtendidos = 0, totalTratamiento = 0, totalDerivados = 0, sumaEdades = 0;

    for (const auto& p : lista) {
        sumaEdades += p.edad;
        if (p.estado == "Atendido" || p.estado == "atendido") totalAtendidos++;
        else if (p.estado == "En tratamiento" || p.estado == "en tratamiento") totalTratamiento++;
        else if (p.estado == "Derivado" || p.estado == "derivado") totalDerivados++;
    }

    double promedioEdad = (double)sumaEdades / lista.size();

    cout << "\n=========================================\n";
    cout << "         REPORTE FINAL DEL SISTEMA\n";
    cout << "=========================================\n";
    cout << "Total de pacientes en el sistema: " << lista.size() << "\n";
    cout << "Edad promedio de los pacientes: " << fixed << setprecision(1) << promedioEdad << " anios\n";
    cout << "\n--- Desglose por Estado ---\n";
    cout << "> Atendidos y dados de alta: " << totalAtendidos << "\n";
    cout << "> Actualmente en tratamiento: " << totalTratamiento << "\n";
    cout << "> Derivados a otras areas: " << totalDerivados << "\n";
    cout << "=========================================\n";
}