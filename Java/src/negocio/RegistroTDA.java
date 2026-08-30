package estudiante.negocio;

import estudiante.modelo.Estudiante;

// Muestra la interfaz y los metodos que se implementaran en la
// clase RegistroEstudiantes
public interface RegistroTDA {
    boolean registrar(Estudiante obj);
    void listar();
    Estudiante buscarPorId(int id);
    boolean modificar(int id, String nombre, int edad, double promedio);
    boolean eliminar(int id);
    int getCantidad();
    int getCapacidad();
}
