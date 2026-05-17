#include <iostream>
#include <string>
#include <iomanip> // Formatea la salida del promedio.

using namespace std;

// CLASE ALUMNO.
class Alumno {
private:
    string nombres;
    string apellidos;
    string carnet;
    string email;
    string telefono;
    double notas[5];  // Arreglo fijo para las 5 notas.

public:
    // Constructor por defecto: inicializando las notas en 0.0.
    Alumno() {
        for (int i = 0; i < 5; i++) {
            notas[i] = 0.0;
        }
    }

    // Métodos para establecer los datos del alumno.
    void setNombres(const string& nom)        { nombres = nom; }
    void setApellidos(const string& ape)      { apellidos = ape; }
    void setCarnet(const string& car)          { carnet = car; }
    void setEmail(const string& em)           { email = em; }
    void setTelefono(const string& tel)       { telefono = tel; }

    // Establece la nota en la posición 'indice' (0 a 4) solo si es válida (0-10).
    bool setNota(int indice, double valor) {
        if (valor >= 0.0 && valor <= 10.0) {
            notas[indice] = valor;
            return true;  // Nota válida y asignada.
        }
        return false;     // Nota fuera de rango.
    }

    // Calcula el promedio de las 5 notas.
    double calcularPromedio() const {
        double suma = 0.0;
        for (int i = 0; i < 5; i++) {
            suma += notas[i];
        }
        return suma / 5.0;
    }

    // Muestra en consola toda la información del alumno.
    void mostrarInfo() const {
        cout << "Nombres   : " << nombres << endl;
        cout << "Apellidos : " << apellidos << endl;
        cout << "Carnet     : " << carnet << endl;
        cout << "Email     : " << email << endl;
        cout << "Telefono  : " << telefono << endl;
        cout << "Notas     : ";
        for (int i = 0; i < 5; i++) {
            cout << notas[i] << " ";
        }
        cout << endl;
        cout << "Promedio  : " << fixed << setprecision(2) << calcularPromedio() << endl;
        cout << "----------------------------------------" << endl;
    }
};

// CLASE NODO (auto‑referenciada).
class Nodo {
public:
    Alumno alumno;      // Objeto Alumno que guarda el nodo.
    Nodo* siguiente;    // Puntero al siguiente nodo (auto‑referencia).

    // Constructor: recibe un Alumno y deja el puntero siguiente en nullptr.
    Nodo(const Alumno& a) : alumno(a), siguiente(nullptr) {}
};

// CLASE LISTA ENLAZADA.
class ListaEnlazada {
private:
    Nodo* cabeza;       // Puntero al primer nodo de la lista.

public:
    // Constructor: inicializa la lista vacía.
    ListaEnlazada() : cabeza(nullptr) {}

    // Inserta un nuevo alumno al inicio de la lista (más sencillo y rápido).
    void insertar(const Alumno& a) {
        Nodo* nuevo = new Nodo(a);      // Pedir memoria dinámica para el nodo.
        nuevo->siguiente = cabeza;      // El nuevo nodo apunta al antiguo primer nodo.
        cabeza = nuevo;                 // Ahora cabeza es el nuevo nodo.
    }

    // Recorre la lista con un while y muestra la información de cada alumno.
    void mostrar() const {
        if (cabeza == nullptr) {
            cout << "La lista esta vacia." << endl;
            return;
        }
        Nodo* actual = cabeza;          // Comenzamos desde la cabeza.
        while (actual != nullptr) {     // Mientras no lleguemos al final (nullptr).
            actual->alumno.mostrarInfo(); // Mostramos los datos del alumno del nodo actual.
            actual = actual->siguiente;   // Avanzamos al siguiente nodo.
        }
    }

    // Destructor: libera toda la memoria dinámica usada por los nodos.
    ~ListaEnlazada() {
        Nodo* actual = cabeza;
        while (actual != nullptr) {
            Nodo* temp = actual;        // Guardamos el nodo actual.
            actual = actual->siguiente; // Movemos al siguiente antes de borrar.
            delete temp;                // Liberamos la memoria del nodo.
        }
    }
};

// FUNCIÓN AUXILIAR PARA SOLICITAR DATOS.
Alumno pedirDatosAlumno() {
    Alumno nuevo;
    string entradaStr;
    double nota;

    cin.ignore(); // Limpiar el buffer antes de leer cadenas (por si quedó un '\n').

    cout << "\n--- Ingreso de nuevo alumno ---\n";
    cout << "Nombres   : ";
    getline(cin, entradaStr);
    nuevo.setNombres(entradaStr);

    cout << "Apellidos : ";
    getline(cin, entradaStr);
    nuevo.setApellidos(entradaStr);

    cout << "Carnet     : ";
    getline(cin, entradaStr);
    nuevo.setCarnet(entradaStr);

    cout << "Email     : ";
    getline(cin, entradaStr);
    nuevo.setEmail(entradaStr);

    cout << "Telefono  : ";
    getline(cin, entradaStr);
    nuevo.setTelefono(entradaStr);

    // Solicitar las 5 notas con validación.
    cout << "Ingrese las 5 notas (0 a 10):\n";
    for (int i = 0; i < 5; i++) {
        bool notaValida = false;
        while (!notaValida) { // Repete hasta que se ingrese un valor válido.
            cout << "  Nota " << (i + 1) << ": ";
            cin >> nota;
            if (nuevo.setNota(i, nota)) {
                notaValida = true;   // La nota fue aceptada.
            } else {
                cout << "  Error: la nota debe estar entre 0 y 10. Intente de nuevo.\n";
            }
        }
    }

    cin.ignore(); // Limpiar el '\n' que queda después de leer las notas.
    return nuevo;
}

// PROGRAMA PRINCIPAL.
int main() {
    ListaEnlazada lista;   // Crear la lista enlazada (vacía)
    char opcion;

    cout << "===== SISTEMA DE REGISTRO DE ALUMNOS (Lista Enlazada) =====\n";

    // Bucle para agregar alumnos dinámicamente.
    do {
        Alumno nuevoAlumno = pedirDatosAlumno();  // Pedir todos los datos del alumno.
        lista.insertar(nuevoAlumno);               // Insertar en la lista.
        cout << "\nDesea agregar otro alumno? (s/n): ";
        cin >> opcion;
    } while (opcion == 's' || opcion == 'S');

    // Mostrar todos los alumnos registrados
    cout << "\n========== LISTADO DE ALUMNOS ==========\n";
    lista.mostrar();

    // La lista se destruye automáticamente al salir de main (se llama al destructor).
    return 0;
}