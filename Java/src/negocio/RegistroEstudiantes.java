package estudiante.negocio;

import estudiante.modelo.Estudiante;

public class RegistroEstudiantes implements RegistroTDA {

    private final int capacidad;
    private final Estudiante[] estudiantes;
    private int cantidad;

    public RegistroEstudiantes(int capacidad) {
        if (capacidad <= 0) {
            throw new IllegalArgumentException("La capacidad debe ser mayor a 0.");
        }
        this.capacidad = capacidad;
        this.estudiantes = new Estudiante[capacidad];
        this.cantidad = 0;
    }

    // CREATE (Agregar un estudiante)
    @Override
    public boolean registrar(Estudiante nuevo) {
        if (nuevo == null) {
            throw new IllegalArgumentException("El estudiante no puede ser nulo.");
        }
        if (existeId(nuevo.getId())) {
            System.out.println("Ya existe un estudiante con el id " + nuevo.getId() + ".");
            return false;
        }
        if (cantidad >= capacidad) {
            System.out.println("No existe espacio disponible.");
            return false;
        }
        estudiantes[cantidad] = nuevo;
        cantidad++;
        return true;
    }

    // READ (Listar estudiantes y buscar por id)
    @Override
    public void listar() {
        if (cantidad == 0) {
            System.out.println("No hay estudiantes registrados.");
            return;
        }
        for (int i = 0; i < cantidad; i++) {
            estudiantes[i].mostrarEstado();
        }
    }

    @Override
    public Estudiante buscarPorId(int id) {
        for (int i = 0; i < cantidad; i++) {
            if (estudiantes[i].getId() == id) {
                return estudiantes[i];
            }
        }
        return null;
    }

    // UPDATE (Modificar estudiante)
    @Override
    public boolean modificar(int id, String nombre, int edad, double promedio) {
        Estudiante encontrado = buscarPorId(id);
        if (encontrado == null) {
            System.out.println("No se encontro un estudiante con el id " + id + ".");
            return false;
        }
        encontrado.actualizarDatos(nombre, edad, promedio);
        return true;
    }

    // DELETE (Eliminar estudiante)
    @Override
    public boolean eliminar(int id) {
        int posicion = -1;
        for (int i = 0; i < cantidad; i++) {
            if (estudiantes[i].getId() == id) {
                posicion = i;
                break;
            }
        }
        if (posicion == -1) {
            System.out.println("No se encontro un estudiante con el id " + id + ".");
            return false;
        }
        for (int i = posicion; i < cantidad - 1; i++) {
            estudiantes[i] = estudiantes[i + 1];
        }
        estudiantes[cantidad - 1] = null;
        cantidad--;
        return true;
    }

    @Override
    public int getCantidad() {
        return cantidad;
    }

    @Override
    public int getCapacidad() {
        return capacidad;
    }

    // Verifica si existe un estudiante con el id dado
    private boolean existeId(int id) {
        return buscarPorId(id) != null;
    }
}
