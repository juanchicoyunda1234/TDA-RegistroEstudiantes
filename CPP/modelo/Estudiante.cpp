#ifndef ESTUDIANTE_CPP
#define ESTUDIANTE_CPP

#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>

class Estudiante {
    // Clase estudiante con atributos id, nombre, edad y promedio.
    // El id es inmutable y no puede ser negativo.
    // El nombre no puede estar vacio.
    // La edad no puede ser negativa.
    // El promedio debe estar entre 0 y 10.

private:
    const int id;
    std::string nombre;
    int edad;
    double promedio;

    static bool nombreVacio(const std::string& texto) {
        for (char c : texto) {
            if (!std::isspace(static_cast<unsigned char>(c))) {
                return false;
            }
        }
        return true;
    }

    static void validarDatos(const std::string& nombre, int edad, double promedio) {
        if (nombreVacio(nombre)) {
            throw std::invalid_argument("El nombre no puede estar vacio.");
        }
        if (edad < 0) {
            throw std::invalid_argument("La edad no puede ser negativa.");
        }
        if (promedio < 0 || promedio > 10) {
            throw std::invalid_argument("El promedio debe estar entre 0 y 10.");
        }
    }

public:
    Estudiante(int id, const std::string& nombre, int edad, double promedio)
        : id(id), nombre(nombre), edad(edad), promedio(promedio) {
        if (id < 0) {
            throw std::invalid_argument("El id no puede ser negativo.");
        }
        validarDatos(this->nombre, this->edad, this->promedio);
    }

    int getId() const {
        return id;
    }

    std::string getNombre() const {
        return nombre;
    }

    int getEdad() const {
        return edad;
    }

    double getPromedio() const {
        return promedio;
    }

    void actualizarDatos(const std::string& nombre, int edad, double promedio) {
        validarDatos(nombre, edad, promedio);
        this->nombre = nombre;
        this->edad = edad;
        this->promedio = promedio;
    }

    void mostrarEstado() const {
        std::cout << "ID: " << id
                  << " | Nombre: " << nombre
                  << " | Edad: " << edad
                  << " | Promedio: " << promedio
                  << std::endl;
    }
};

#endif
