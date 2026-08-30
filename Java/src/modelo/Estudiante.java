package estudiante.modelo;

public class Estudiante {
    // Clase estudiante con atributos id, nombre, edad y promedio.
    // El id es inmutable y no puede ser negativo.
    // El nombre no puede estar vacío.
    // La edad no puede ser negativa.
    // El promedio debe estar entre 0 y 10.

    private final int id;
    private String nombre;
    private int edad;
    private double promedio;

    public Estudiante(int id, String nombre, int edad, double promedio) {
        if (id < 0) {
            throw new IllegalArgumentException("El id no puede ser negativo.");
        }
        if (nombre == null || nombre.isBlank()) {
            throw new IllegalArgumentException("El nombre no puede estar vacio.");
        }
        if (edad < 0) {
            throw new IllegalArgumentException("La edad no puede ser negativa.");
        }
        if (promedio < 0 || promedio > 10) {
            throw new IllegalArgumentException("El promedio debe estar entre 0 y 10.");
        }

        this.id = id;
        this.nombre = nombre;
        this.edad = edad;
        this.promedio = promedio;
    }

    public int getId() {
        return id;
    }

    public String getNombre() {
        return nombre;
    }

    public int getEdad() {
        return edad;
    }

    public double getPromedio() {
        return promedio;
    }

    public void actualizarDatos(String nombre, int edad, double promedio) {
        if (nombre == null || nombre.isBlank()) {
            throw new IllegalArgumentException("El nombre no puede estar vacio.");
        }
        if (edad < 0) {
            throw new IllegalArgumentException("La edad no puede ser negativa.");
        }
        if (promedio < 0 || promedio > 10) {
            throw new IllegalArgumentException("El promedio debe estar entre 0 y 10.");
        }
        this.nombre = nombre;
        this.edad = edad;
        this.promedio = promedio;
    }

    public void mostrarEstado() {
        System.out.println("ID: " + id + " | Nombre: " + nombre
                + " | Edad: " + edad + " | Promedio: " + promedio);
    }
}
