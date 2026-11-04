#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// CLASE CLIENTE
class Cliente {
private:
    int cuenta;
    string nombre;
    double monto;

public:
    Cliente(int c, string n, double m);

    int getCuenta() const;
    string getNombre() const;
    double getMonto() const;
};

// Constructor de Cliente
Cliente::Cliente(int c, string n, double m) {
    cuenta = c;
    nombre = n;
    monto = m;
}

// Metodos get
int Cliente::getCuenta() const {
    return cuenta;
}

string Cliente::getNombre() const {
    return nombre;
}

double Cliente::getMonto() const {
    return monto;
}


// CLASE ARCHIVO CLIENTES TEXTO
class ArchivoClientesTexto {
private:
    string nombreArchivo;

public:
    ArchivoClientesTexto(string nombre);
    bool agregarCliente(const Cliente &cliente);
};

// Constructor
ArchivoClientesTexto::ArchivoClientesTexto(string nombre) {
    nombreArchivo = nombre;
}

// Metodo para agregar un cliente al archivo
bool ArchivoClientesTexto::agregarCliente(
    const Cliente &cliente) {

    ofstream archivo;

    archivo.open(nombreArchivo,
                 ios::out | ios::app);

    // Verificar que el archivo se abrio
    if (!archivo) {
        return false;
    }

    // Escribir los datos del cliente
    archivo << cliente.getCuenta() << " "
            << cliente.getNombre() << " "
            << cliente.getMonto() << endl;

    archivo.close();

    return true;
}


// PROGRAMA PRINCIPAL
int main() {
    ArchivoClientesTexto libreta("clientes.txt");

    int cuenta;
    string nombre;
    double monto;

    cout << "REGISTRO DE CLIENTES - LIBRETA DE AHORRO\n";
    cout << "Escriba 0 como numero de cuenta "
         << "para terminar.\n\n";

    while (true) {
        cout << "Numero de cuenta: ";

        if (!(cin >> cuenta)) {
            cerr << "Error: se esperaba un numero de cuenta.\n";
            return 1;
        }

        if (cuenta == 0)
            break;

        if (cuenta < 0) {
            cout << "La cuenta debe ser positiva.\n";
            continue;
        }

        cout << "Nombre (sin espacios): ";
        if (!(cin >> nombre))
            return 1;

        cout << "Monto de ahorro: ";
        if (!(cin >> monto)) {
            cerr << "Error: monto no valido.\n";
            return 1;
        }

        if (monto < 0) {
            cout << "El monto no puede ser negativo.\n";
            continue;
        }

        // Crear el objeto Cliente
        Cliente cliente(cuenta, nombre, monto);

        // Guardar el cliente en el archivo
        if (libreta.agregarCliente(cliente)) {
            cout << "Cliente guardado correctamente.\n\n";
        } else {
            cerr << "No se pudo escribir en clientes.txt.\n";
            return 1;
        }
    }

    cout << "Captura finalizada.\n";

    return 0;
}