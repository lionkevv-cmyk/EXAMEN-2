#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Proyecto {
private:
    int codigo;
    string nombre;
    string fechaInicio;
    string fechaFin;
public:
    Proyecto(int c, string n, string fi, string ff) {
        codigo = c;
        nombre = n;
        fechaInicio = fi;
        fechaFin = ff;
    }
    int getCodigo() { return codigo; }
    void mostrar() {
        cout << "Codigo: " << codigo
             << " | Nombre: " << nombre
             << " | Inicio: " << fechaInicio
             << " | Fin: " << fechaFin << endl;
    }
};

class Empleado {
private:
    int id;
    string nombre;
    string categoria; // Administrador, Operario, Peon
    double salario;
    string direccion;
    vector<int> proyectosAsignados;
public:
    Empleado(int i, string n, string c, double s, string d) {
        id = i;
        nombre = n;
        categoria = c;
        salario = s;
        direccion = d;
    }
    int getId() { return id; }
    void asignarProyecto(int codigoProyecto) {
        proyectosAsignados.push_back(codigoProyecto);
    }
    void mostrar() {
        cout << "ID: " << id
             << " | Nombre: " << nombre
             << " | Categoria: " << categoria
             << " | Salario: " << salario
             << " | Direccion: " << direccion << endl;
        cout << "Proyectos asignados: ";
        if (proyectosAsignados.empty()) {
            cout << "Ninguno";
        } else {
            for (int p : proyectosAsignados) cout << p << " ";
        }
        cout << endl;
    }
};

int main() {
    vector<Empleado> empleados;
    vector<Proyecto> proyectos;
    int opcion;

    do {
        cout << "\n--- Menu Principal ---\n";
        cout << "1. Crear empleado\n";
        cout << "2. Crear proyecto\n";
        cout << "3. Listar empleados\n";
        cout << "4. Listar proyectos\n";
        cout << "5. Asignar proyecto a empleado\n";
        cout << "6. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            int id;
            string nombre, categoria, direccion;
            double salario;
            cout << "Ingrese ID del empleado: ";
            cin >> id;
            cin.ignore();
            cout << "Ingrese nombre del empleado: ";
            getline(cin, nombre);
            cout << "Ingrese categoria (Administrador/Operario/Peon): ";
            getline(cin, categoria);
            cout << "Ingrese salario (250000 - 500000): ";
            cin >> salario;
            if (salario < 250000 || salario > 500000) {
                cout << "Salario fuera de rango, se asigna 250000 por defecto.\n";
                salario = 250000;
            }
            cin.ignore();
            cout << "Ingrese direccion (si deja vacio se asigna San Jose): ";
            getline(cin, direccion);
            if (direccion.empty()) direccion = "San Jose";
            empleados.push_back(Empleado(id, nombre, categoria, salario, direccion));
        } else if (opcion == 2) {
            int codigo;
            string nombre, fi, ff;
            cout << "Ingrese codigo del proyecto: ";
            cin >> codigo;
            cin.ignore();
            cout << "Ingrese nombre del proyecto: ";
            getline(cin, nombre);
            cout << "Ingrese fecha de inicio: ";
            getline(cin, fi);
            cout << "Ingrese fecha de fin: ";
            getline(cin, ff);
            proyectos.push_back(Proyecto(codigo, nombre, fi, ff));
        } else if (opcion == 3) {
            cout << "\n--- Lista de empleados ---\n";
            for (auto &e : empleados) e.mostrar();
        } else if (opcion == 4) {
            cout << "\n--- Lista de proyectos ---\n";
            for (auto &p : proyectos) p.mostrar();
        } else if (opcion == 5) {
            int idEmp, codPro;
            cout << "Ingrese ID del empleado: ";
            cin >> idEmp;
            cout << "Ingrese codigo del proyecto: ";
            cin >> codPro;
            bool encontrado = false;
            for (auto &e : empleados) {
                if (e.getId() == idEmp) {
                    e.asignarProyecto(codPro);
                    cout << "Proyecto asignado correctamente.\n";
                    encontrado = true;
                    break;
                }
            }
            if (!encontrado) cout << "Empleado no encontrado.\n";
        }
    } while (opcion != 6);

    return 0;
}

