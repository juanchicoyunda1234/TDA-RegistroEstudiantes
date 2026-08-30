package estudiante.app;

import java.util.Scanner;

import estudiante.modelo.Estudiante;
import estudiante.negocio.RegistroEstudiantes;
import estudiante.negocio.RegistroTDA;

public class Main {

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        RegistroTDA registro = new RegistroEstudiantes(28);

        int opcion = -1;
        do {
            System.out.println();
            System.out.println("===== TDA REGISTRO DE ESTUDIANTES =====");
            System.out.println("Ocupados: " + registro.getCantidad() + " de " + registro.getCapacidad());
            System.out.println("1. Registrar estudiante");
            System.out.println("2. Listar estudiantes");
            System.out.println("3. Buscar estudiante");
            System.out.println("4. Modificar estudiante");
            System.out.println("5. Eliminar estudiante");
            System.out.println("0. Salir");
            System.out.print("Seleccione una opcion: ");
            if (!sc.hasNextLine()) {
                break;
            }
            try {
                opcion = Integer.parseInt(sc.nextLine().trim());
            } catch (NumberFormatException e) {
                System.out.println("Opcion invalida.");
                opcion = -1;
                continue;
            }

            switch (opcion) {
                case 1: {
                    try {
                        System.out.print("ID: ");
                        int id = Integer.parseInt(sc.nextLine().trim());
                        System.out.print("Nombre: ");
                        String nombre = sc.nextLine();
                        System.out.print("Edad: ");
                        int edad = Integer.parseInt(sc.nextLine().trim());
                        System.out.print("Promedio (0-10): ");
                        double promedio = Double.parseDouble(sc.nextLine().trim());

                        Estudiante nuevo = new Estudiante(id, nombre, edad, promedio);
                        boolean exito = registro.registrar(nuevo);
                        if (exito) {
                            System.out.println("Estudiante registrado.");
                        }
                    } catch (NumberFormatException e) {
                        System.out.println("Datos invalidos: dato numerico invalido.");
                    } catch (IllegalArgumentException e) {
                        System.out.println("Datos invalidos: " + e.getMessage());
                    }
                    break;
                }
                case 2:
                    registro.listar();
                    break;
                case 3: {
                    try {
                        System.out.print("ID a buscar: ");
                        int id = Integer.parseInt(sc.nextLine().trim());
                        Estudiante encontrado = registro.buscarPorId(id);
                        if (encontrado == null) {
                            System.out.println("No se encontro un estudiante con ese id.");
                        } else {
                            encontrado.mostrarEstado();
                        }
                    } catch (NumberFormatException e) {
                        System.out.println("Datos invalidos: dato numerico invalido.");
                    }
                    break;
                }
                case 4: {
                    try {
                        System.out.print("ID a modificar: ");
                        int id = Integer.parseInt(sc.nextLine().trim());
                        System.out.print("Nuevo nombre: ");
                        String nombre = sc.nextLine();
                        System.out.print("Nueva edad: ");
                        int edad = Integer.parseInt(sc.nextLine().trim());
                        System.out.print("Nuevo promedio (0-10): ");
                        double promedio = Double.parseDouble(sc.nextLine().trim());

                        boolean exito = registro.modificar(id, nombre, edad, promedio);
                        if (exito) {
                            System.out.println("Estudiante modificado.");
                        }
                    } catch (NumberFormatException e) {
                        System.out.println("Datos invalidos: dato numerico invalido.");
                    } catch (IllegalArgumentException e) {
                        System.out.println("Datos invalidos: " + e.getMessage());
                    }
                    break;
                }
                case 5: {
                    try {
                        System.out.print("ID a eliminar: ");
                        int id = Integer.parseInt(sc.nextLine().trim());
                        boolean exito = registro.eliminar(id);
                        if (exito) {
                            System.out.println("Estudiante eliminado.");
                        }
                    } catch (NumberFormatException e) {
                        System.out.println("Datos invalidos: dato numerico invalido.");
                    }
                    break;
                }
                case 0:
                    System.out.println("Fin del programa.");
                    break;
                default:
                    System.out.println("Opcion invalida.");
            }
        } while (opcion != 0);

        sc.close();
    }
}
