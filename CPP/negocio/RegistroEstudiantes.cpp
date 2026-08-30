#ifndef REGISTROESTUDIANTES_CPP
#define REGISTROESTUDIANTES_CPP

#include <iostream>
#include "RegistroTDA.cpp"

class RegistroEstudiantes : public RegistroTDA {

private:
    const int capacidad;
    Estudiante** estudiantes;
    int cantidad;

    bool existeId(int id) {
        return buscarPorId(id) != nullptr;
    }

public:
    explicit RegistroEstudiantes(int capacidad) : capacidad(capacidad), estudiantes(nullptr), cantidad(0) {
        if (capacidad <= 0) {
            throw std::invalid_argument("La capacidad debe ser mayor a 0.");
        }
        estudiantes = new Estudiante*[capacidad];
        for (int i = 0; i < capacidad; i++) {
            estudiantes[i] = nullptr;
        }
    }

    ~RegistroEstudiantes() override {
        for (int i = 0; i < cantidad; i++) {
            delete estudiantes[i];
            estudiantes[i] = nullptr;
        }
        delete[] estudiantes;
        estudiantes = nullptr;
    }

    RegistroEstudiantes(const RegistroEstudiantes&) = delete;
    RegistroEstudiantes& operator=(const RegistroEstudiantes&) = delete;

    // CREATE (Agregar un estudiante)
    bool registrar(const Estudiante& nuevo) override {
        if (existeId(nuevo.getId())) {
            std::cout << "Ya existe un estudiante con el id " << nuevo.getId() << "." << std::endl;
            return false;
        }
        if (cantidad >= capacidad) {
            std::cout << "No existe espacio disponible." << std::endl;
            return false;
        }
        estudiantes[cantidad] = new Estudiante(nuevo);
        cantidad++;
        return true;
    }

    // READ (Listar estudiantes y buscar por id)
    void listar() const override {
        if (cantidad == 0) {
            std::cout << "No hay estudiantes registrados." << std::endl;
            return;
        }
        for (int i = 0; i < cantidad; i++) {
            estudiantes[i]->mostrarEstado();
        }
    }

    Estudiante* buscarPorId(int id) override {
        for (int i = 0; i < cantidad; i++) {
            if (estudiantes[i]->getId() == id) {
                return estudiantes[i];
            }
        }
        return nullptr;
    }

    // UPDATE (Modificar estudiante)
    bool modificar(int id, const std::string& nombre, int edad, double promedio) override {
        Estudiante* encontrado = buscarPorId(id);
        if (encontrado == nullptr) {
            std::cout << "No se encontro un estudiante con el id " << id << "." << std::endl;
            return false;
        }
        encontrado->actualizarDatos(nombre, edad, promedio);
        return true;
    }

    // DELETE (Eliminar estudiante)
    bool eliminar(int id) override {
        int posicion = -1;
        for (int i = 0; i < cantidad; i++) {
            if (estudiantes[i]->getId() == id) {
                posicion = i;
                break;
            }
        }
        if (posicion == -1) {
            std::cout << "No se encontro un estudiante con el id " << id << "." << std::endl;
            return false;
        }
        delete estudiantes[posicion];
        for (int i = posicion; i < cantidad - 1; i++) {
            estudiantes[i] = estudiantes[i + 1];
        }
        estudiantes[cantidad - 1] = nullptr;
        cantidad--;
        return true;
    }

    int getCantidad() const override {
        return cantidad;
    }

    int getCapacidad() const override {
        return capacidad;
    }
};

#endif
