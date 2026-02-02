#include <iostream>
#include <omp.h>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;

// =========================
// Función para timestamp
// Formato: DD-MM-aaaa HH:MM:SS:ssss
// =========================
string obtenerTimestamp() {
    using namespace chrono;

    auto ahora = system_clock::now();
    auto tiempo = system_clock::to_time_t(ahora);
    auto milisegundos =
        duration_cast<milliseconds>(ahora.time_since_epoch()) % 1000;

    tm tiempoLocal;
    localtime_r(&tiempo, &tiempoLocal);

    stringstream ss;
    ss << setfill('0')
       << setw(2) << tiempoLocal.tm_mday << "-"
       << setw(2) << (tiempoLocal.tm_mon + 1) << "-"
       << (tiempoLocal.tm_year + 1900) << " "
       << setw(2) << tiempoLocal.tm_hour << ":"
       << setw(2) << tiempoLocal.tm_min << ":"
       << setw(2) << tiempoLocal.tm_sec << ":"
       << setw(4) << milisegundos.count();

    return ss.str();
}

int main() {

    int numeroHilos;
    int numeroElementos;
    int opcionLlenado;

    double tiempoInicio;
    double tiempoFin;
    double tiempoEjecucion;

    cout << "========================================\n";
    cout << "  Suma de Arreglos con OpenMP\n";
    cout << "========================================\n\n";

    cout << "Cuantos hilos quieres utilizar: ";
    cin >> numeroHilos;

    cout << "Cuantos elementos tendran los arreglos: ";
    cin >> numeroElementos;

    if (numeroHilos <= 0 || numeroElementos <= 0) {
        cout << "Error: valores invalidos.\n";
        return 1;
    }

    // =========================
    // LOG inicial
    // =========================
    cout << "\n[LOG] Inicio del programa\n";
    cout << "[LOG] Timestamp: " << obtenerTimestamp() << endl;
    cout << "[LOG] Numero de hilos solicitados: " << numeroHilos << endl;
    cout << "[LOG] Numero de elementos por arreglo: " << numeroElementos << endl;

    int* arregloUno = new int[numeroElementos];
    int* arregloDos = new int[numeroElementos];
    int* arregloResultado = new int[numeroElementos];

    cout << "\nComo deseas llenar los arreglos?\n";
    cout << "1) Ingresar valores manualmente\n";
    cout << "2) Llenar con valores aleatorios (0 a 99)\n";
    cout << "Selecciona una opcion: ";
    cin >> opcionLlenado;

    if (opcionLlenado == 1) {

        cout << "\n[LOG] Llenado manual iniciado - "
             << obtenerTimestamp() << endl;

        for (int indice = 0; indice < numeroElementos; indice++) {
            cout << "arregloUno[" << indice << "]: ";
            cin >> arregloUno[indice];
        }

        for (int indice = 0; indice < numeroElementos; indice++) {
            cout << "arregloDos[" << indice << "]: ";
            cin >> arregloDos[indice];
        }

    } else {

        cout << "\n[LOG] Llenado aleatorio iniciado - "
             << obtenerTimestamp() << endl;

        unsigned int semilla =
            static_cast<unsigned int>(omp_get_wtime());

        for (int indice = 0; indice < numeroElementos; indice++) {
            semilla = 1103515245u * semilla + 12345u;
            arregloUno[indice] = semilla % 100;

            semilla = 1103515245u * semilla + 12345u;
            arregloDos[indice] = semilla % 100;
        }
    }

    #ifdef _OPENMP
    omp_set_num_threads(numeroHilos);
    #endif

    // =========================
    // Inicio ejecución
    // =========================
    tiempoInicio = omp_get_wtime();
    cout << "\n[LOG] Inicio de ejecucion - "
         << obtenerTimestamp() << endl;

    #pragma omp parallel for
    for (int indice = 0; indice < numeroElementos; indice++) {
        arregloResultado[indice] =
            arregloUno[indice] + arregloDos[indice];
    }

    // =========================
    // Fin ejecución
    // =========================
    tiempoFin = omp_get_wtime();
    tiempoEjecucion = tiempoFin - tiempoInicio;

    cout << "\n[LOG] Finalizacion de ejecucion - "
         << obtenerTimestamp() << endl;
    cout << "[LOG] Tiempo total de ejecucion: "
         << tiempoEjecucion << " segundos\n";

    #pragma omp parallel
    {
        #pragma omp single
        cout << "[LOG] Hilos OpenMP utilizados: "
             << omp_get_num_threads() << endl;
    }

    bool resultadoCorrecto = true;
    for (int indice = 0; indice < numeroElementos; indice++) {
        if (arregloResultado[indice] !=
            arregloUno[indice] + arregloDos[indice]) {
            resultadoCorrecto = false;
            break;
        }
    }

    cout << "\n[LOG] Validacion final: "
         << (resultadoCorrecto ? "CORRECTA" : "INCORRECTA")
         << endl;

    cout << "[LOG] Fin del programa - "
         << obtenerTimestamp() << endl;

    delete[] arregloUno;
    delete[] arregloDos;
    delete[] arregloResultado;

    return 0;
}