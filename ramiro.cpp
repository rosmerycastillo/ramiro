#include <iostream>
#include <string>
#include <vector>  
#include <iomanip>

using namespace std;

const float NOTA_MINIMA = 70.0;

static void llenarDatos(vector<string>& nombres, vector<float>& notas, int n) {
    for (int i = 0; i < n; i++) {
        cout << "\nEstudiante " << (i + 1) << " - Nombre: ";
        getline(cin, nombres[i]);
        do {
            cout << "Nota final (0-100): ";
            cin >> notas[i];
            if (notas[i] < 0 || notas[i] > 100) {
                cout << "[ERROR] La nota debe estar entre 0 y 100." << endl;
            }
        } while (notas[i] < 0 || notas[i] > 100);
        cin.ignore();
    }
}

static void mostrarDatos(const vector<string>& nombres, const vector<float>& notas, int n) {
    cout << "\n==========================================" << endl;
    cout << left << setw(20) << "Estudiante" << setw(10) << "Nota" << "Estatus" << endl;
    cout << "------------------------------------------" << endl;
    for (int i = 0; i < n; i++) {
        string estatus = (notas[i] >= NOTA_MINIMA) ? "Aprobado" : "Reprobado";
        cout << left << setw(20) << nombres[i]
            << fixed << setprecision(2) << setw(10) << notas[i]
            << estatus << endl;
    }
}


static float calcularPromedio(const vector<float>& notas, int n) {
    float suma = 0;
    for (int i = 0; i < n; i++) suma += notas[i];
    return (n > 0) ? (suma / n) : 0;
}


static void buscarMaximo(const vector<string>& nombres, const vector<float>& notas, int n) {
    int pos = 0;
    for (int i = 1; i < n; i++) if (notas[i] > notas[pos]) pos = i;
    cout << "Nota mas alta: " << nombres[pos] << " (" << notas[pos] << ")" << endl;
}

static void buscarMinimo(const vector<string>& nombres, const vector<float>& notas, int n) {
    int pos = 0;
    for (int i = 1; i < n; i++) if (notas[i] < notas[pos]) pos = i;
    cout << "Nota mas baja: " << nombres[pos] << " (" << notas[pos] << ")" << endl;
}


static void contarEstatus(const vector<float>& notas, int n) {
    int apr = 0, rep = 0;
    for (int i = 0; i < n; i++) (notas[i] >= NOTA_MINIMA) ? apr++ : rep++;
    cout << "Aprobados: " << apr << " | Reprobados: " << rep << endl;
}

int main() {
    int n;

    cout << "==========================" << endl;
    cout << " Registro de calificacion " << endl;
    cout << "        Estudiantil     " << endl;
    cout << "==========================" << endl;

    cout << "Cantidad de estudiantes: ";
    cin >> n;
    cin.ignore();

    vector<string> nombres(n);
    vector<float> calificaciones(n);


    llenarDatos(nombres, calificaciones, n);
    mostrarDatos(nombres, calificaciones, n);

    cout << "\n--- ESTADISTICAS ---" << endl;
    buscarMaximo(nombres, calificaciones, n);
    buscarMinimo(nombres, calificaciones, n);
    cout << "Promedio del grupo: " << fixed << setprecision(2) << calcularPromedio(calificaciones, n) << endl;
    contarEstatus(calificaciones, n);

    return 0;
}