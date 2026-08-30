#ifndef REGISTROTDA_CPP
#define REGISTROTDA_CPP

#include "../modelo/Estudiante.cpp"

// Contrato del TDA (equivalente a la interfaz Java RegistroTDA).
// En C++ se modela como clase abstracta con metodos virtuales puros.
class RegistroTDA {
public:
    virtual ~RegistroTDA() = default;

    virtual bool registrar(const Estudiante& obj) = 0;
    virtual void listar() const = 0;
    virtual Estudiante* buscarPorId(int id) = 0;
    virtual bool modificar(int id, const std::string& nombre, int edad, double promedio) = 0;
    virtual bool eliminar(int id) = 0;
    virtual int getCantidad() const = 0;
    virtual int getCapacidad() const = 0;
};

#endif
