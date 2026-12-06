#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

class Computadora {
private:
    int codigo;
    string marca;
    int memoriaRAM;
    bool disponible;
    bool danada;

public:
    Computadora(int cod, string mar, int ram) {
        codigo = cod;
        marca = mar;
        memoriaRAM = (ram > 0) ? ram : 1;
        disponible = true;
        danada = false;
    }

    int getCodigo() const { return codigo; }
    string getMarca() const { return marca; }
    int getMemoriaRAM() const { return memoriaRAM; }
    bool getDisponible() const { return disponible; }
    bool getDanada() const { return danada; }

    void setCodigo(int cod) { codigo = cod; }
    void setMarca(string mar) { marca = mar; }
    void setMemoriaRAM(int ram) {
        if (ram > 0) {
            memoriaRAM = ram;
        } else {
            cout << "La memoria RAM debe ser mayor que cero.\n";
        }
    }
    void setDisponible(bool estado) { disponible = estado; }
    void setDanada(bool estado) { danada = estado; }

    void asignar() {
        if (disponible && !danada) {
            disponible = false;
            cout << "La computadora fue asignada correctamente.\n";
        } else if (danada) {
            cout << "No se puede asignar: la computadora esta danada.\n";
        } else {
            cout << "No se puede asignar: la computadora esta ocupada.\n";
        }
    }

    void liberar() {
        if (danada) {
            cout << "No se puede liberar: la computadora sigue danada.\n";
        } else if (!disponible) {
            disponible = true;
            cout << "La computadora fue liberada.\n";
        } else {
            cout << "La computadora ya se encuentra disponible.\n";
        }
    }

    void reportarDano() {
        danada = true;
        disponible = false;
        cout << "El dano fue reportado. El equipo queda fuera de servicio.\n";
    }

    void reparar() {
        if (danada) {
            danada = false;
            disponible = true;
            cout << "La computadora fue reparada y esta disponible.\n";
        } else {
            cout << "Esta computadora no tiene danos reportados.\n";
        }
    }

    void mostrarInformacion() const {
        cout << "Codigo: " << codigo
             << " | Marca: " << marca
             << " | RAM: " << memoriaRAM << " GB"
             << " | Estado: " << (disponible ? "Disponible" : "Ocupada")
             << " | Danada: " << (danada ? "Si" : "No") << "\n";
    }
};

int leerEntero(string mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            return valor;
        }
        cout << "Entrada no valida. Intente nuevamente.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    vector<Computadora> equipos;
    int cantidad;

    cout << "=== REGISTRO DEL LABORATORIO DE INFORMATICA ===\n";
    do {
        cantidad = leerEntero("Cuantas computadoras desea registrar? (minimo 3): ");
        if (cantidad < 3) cout << "Debe registrar al menos 3 computadoras.\n";
    } while (cantidad < 3);

    for (int i = 0; i < cantidad; i++) {
        int codigo, ram;
        string marca;

        cout << "\nComputadora " << i + 1 << "\n";
        codigo = leerEntero("Codigo: ");
        cout << "Marca: ";
        cin >> ws;
        getline(cin, marca);
        do {
            ram = leerEntero("Memoria RAM (GB): ");
            if (ram <= 0) cout << "La RAM debe ser mayor que cero.\n";
        } while (ram <= 0);

        equipos.push_back(Computadora(codigo, marca, ram));
    }

    int opcion;
    do {
        cout << "\n========== MENU PRINCIPAL ==========\n";
        cout << "1. Mostrar todas las computadoras\n";
        cout << "2. Seleccionar una computadora\n";
        cout << "3. Salir\n";
        opcion = leerEntero("Seleccione una opcion: ");

        if (opcion == 1) {
            cout << "\n--- LISTA DE COMPUTADORAS ---\n";
            for (const Computadora& equipo : equipos) {
                equipo.mostrarInformacion();
            }
        } else if (opcion == 2) {
            cout << "\n--- EQUIPOS REGISTRADOS ---\n";
            for (size_t i = 0; i < equipos.size(); i++) {
                cout << i + 1 << ". ";
                equipos[i].mostrarInformacion();
            }

            int seleccion = leerEntero("Elija el numero del equipo: ");
            if (seleccion < 1 || seleccion > static_cast<int>(equipos.size())) {
                cout << "Numero de equipo no valido.\n";
                continue;
            }

            int accion;
            cout << "\n1. Asignar\n2. Liberar\n3. Reportar dano\n4. Reparar\n";
            accion = leerEntero("Seleccione una operacion: ");

            switch (accion) {
                case 1: equipos[seleccion - 1].asignar(); break;
                case 2: equipos[seleccion - 1].liberar(); break;
                case 3: equipos[seleccion - 1].reportarDano(); break;
                case 4: equipos[seleccion - 1].reparar(); break;
                default: cout << "Operacion no valida.\n";
            }
        } else if (opcion == 3) {
            cout << "Programa finalizado.\n";
        } else {
            cout << "Opcion no valida. Intente nuevamente.\n";
        }
    } while (opcion != 3);

    return 0;
}
