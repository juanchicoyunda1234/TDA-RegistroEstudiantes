#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>
#include "../negocio/RegistroEstudiantes.cpp"

static bool leerLinea(std::string& linea) {
    if (!std::getline(std::cin, linea)) {
        return false;
    }
    return true;
}

static std::string recortar(const std::string& texto) {
    size_t inicio = 0;
    while (inicio < texto.size() && std::isspace(static_cast<unsigned char>(texto[inicio]))) {
        inicio++;
    }
    size_t fin = texto.size();
    while (fin > inicio && std::isspace(static_cast<unsigned char>(texto[fin - 1]))) {
        fin--;
    }
    return texto.substr(inicio, fin - inicio);
}

int main() {
    RegistroEstudiantes registroImpl(28);
    RegistroTDA& registro = registroImpl;

    int opcion = -1;
    do {
        std::cout << std::endl;
        std::cout << "===== TDA REGISTRO DE ESTUDIANTES =====" << std::endl;
        std::cout << "Ocupados: " << registro.getCantidad() << " de " << registro.getCapacidad() << std::endl;
        std::cout << "1. Registrar estudiante" << std::endl;
        std::cout << "2. Listar estudiantes" << std::endl;
        std::cout << "3. Buscar estudiante" << std::endl;
        std::cout << "4. Modificar estudiante" << std::endl;
        std::cout << "5. Eliminar estudiante" << std::endl;
        std::cout << "0. Salir" << std::endl;
        std::cout << "Seleccione una opcion: ";

        std::string lineaOpcion;
        if (!leerLinea(lineaOpcion)) {
            break;
        }
        try {
            opcion = std::stoi(recortar(lineaOpcion));
        } catch (const std::exception&) {
            std::cout << "Opcion invalida." << std::endl;
            opcion = -1;
            continue;
        }

        switch (opcion) {
            case 1: {
                try {
                    std::string linea;
                    std::cout << "ID: ";
                    if (!leerLinea(linea)) {
                        opcion = 0;
                        break;
                    }
                    int id = std::stoi(recortar(linea));
                    std::cout << "Nombre: ";
                    if (!leerLinea(linea)) {
                        opcion = 0;
                        break;
                    }
                    std::string nombre = linea;
                    std::cout << "Edad: ";
                    if (!leerLinea(linea)) {
                        opcion = 0;
                        break;
                    }
                    int edad = std::stoi(recortar(linea));
                    std::cout << "Promedio (0-10): ";
                    if (!leerLinea(linea)) {
                        opcion = 0;
                        break;
                    }
                    double promedio = std::stod(recortar(linea));

                    Estudiante nuevo(id, nombre, edad, promedio);
                    bool exito = registro.registrar(nuevo);
                    if (exito) {
                        std::cout << "Estudiante registrado." << std::endl;
                    }
                } catch (const std::invalid_argument& e) {
                    std::cout << "Datos invalidos: " << e.what() << std::endl;
                } catch (const std::out_of_range&) {
                    std::cout << "Datos invalidos: numero fuera de rango." << std::endl;
                }
                break;
            }
            case 2:
                registro.listar();
                break;
            case 3: {
                try {
                    std::string linea;
                    std::cout << "ID a buscar: ";
                    if (!leerLinea(linea)) {
                        opcion = 0;
                        break;
                    }
                    int id = std::stoi(recortar(linea));
                    Estudiante* encontrado = registro.buscarPorId(id);
                    if (encontrado == nullptr) {
                        std::cout << "No se encontro un estudiante con ese id." << std::endl;
                    } else {
                        encontrado->mostrarEstado();
                    }
                } catch (const std::exception&) {
                    std::cout << "Datos invalidos: el id debe ser numerico." << std::endl;
                }
                break;
            }
            case 4: {
                try {
                    std::string linea;
                    std::cout << "ID a modificar: ";
                    if (!leerLinea(linea)) {
                        opcion = 0;
                        break;
                    }
                    int id = std::stoi(recortar(linea));
                    std::cout << "Nuevo nombre: ";
                    if (!leerLinea(linea)) {
                        opcion = 0;
                        break;
                    }
                    std::string nombre = linea;
                    std::cout << "Nueva edad: ";
                    if (!leerLinea(linea)) {
                        opcion = 0;
                        break;
                    }
                    int edad = std::stoi(recortar(linea));
                    std::cout << "Nuevo promedio (0-10): ";
                    if (!leerLinea(linea)) {
                        opcion = 0;
                        break;
                    }
                    double promedio = std::stod(recortar(linea));

                    bool exito = registro.modificar(id, nombre, edad, promedio);
                    if (exito) {
                        std::cout << "Estudiante modificado." << std::endl;
                    }
                } catch (const std::invalid_argument& e) {
                    std::cout << "Datos invalidos: " << e.what() << std::endl;
                } catch (const std::out_of_range&) {
                    std::cout << "Datos invalidos: numero fuera de rango." << std::endl;
                }
                break;
            }
            case 5: {
                try {
                    std::string linea;
                    std::cout << "ID a eliminar: ";
                    if (!leerLinea(linea)) {
                        opcion = 0;
                        break;
                    }
                    int id = std::stoi(recortar(linea));
                    bool exito = registro.eliminar(id);
                    if (exito) {
                        std::cout << "Estudiante eliminado." << std::endl;
                    }
                } catch (const std::exception&) {
                    std::cout << "Datos invalidos: el id debe ser numerico." << std::endl;
                }
                break;
            }
            case 0:
                std::cout << "Fin del programa." << std::endl;
                break;
            default:
                std::cout << "Opcion invalida." << std::endl;
        }
    } while (opcion != 0);

    return 0;
}
