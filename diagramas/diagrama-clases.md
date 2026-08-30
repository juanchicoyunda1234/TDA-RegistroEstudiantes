# Diagrama de clases - TDA Registro de Estudiantes

El TDA `RegistroEstudiantes` administra un **arreglo estatico** de objetos `Estudiante`.
`capacidad` es el tamano fisico del arreglo (fijo al construir). `cantidad` es cuantos
registros hay ocupados. El mismo diseno se implementa en Java y en C++.

No hay herencia de dominio: el enunciado no pide una jerarquia de tipos de estudiante.
En C++, `RegistroEstudiantes` hereda de la clase abstracta `RegistroTDA` (equivalente a la
interfaz Java).

```mermaid
classDiagram
    direction TB

    class Estudiante {
        -int id
        -String nombre
        -int edad
        -double promedio
        +Estudiante(id, nombre, edad, promedio)
        +getId() int
        +getNombre() String
        +getEdad() int
        +getPromedio() double
        +actualizarDatos(nombre, edad, promedio) void
        +mostrarEstado() void
    }

    class RegistroTDA {
        <<interface>>
        +registrar(Estudiante) boolean
        +listar() void
        +buscarPorId(id) Estudiante
        +modificar(id, nombre, edad, promedio) boolean
        +eliminar(id) boolean
        +getCantidad() int
        +getCapacidad() int
    }

    class RegistroEstudiantes {
        -int capacidad
        -Estudiante[] estudiantes
        -int cantidad
        +RegistroEstudiantes(capacidad)
        +registrar(Estudiante) boolean
        +listar() void
        +buscarPorId(id) Estudiante
        +modificar(id, nombre, edad, promedio) boolean
        +eliminar(id) boolean
        +getCantidad() int
        +getCapacidad() int
        -existeId(id) boolean
    }

    class Main {
        +main(String[]) void
    }

    RegistroTDA <|.. RegistroEstudiantes : implementa
    RegistroEstudiantes "1" o-- "0..capacidad" Estudiante : arreglo estatico
    Main ..> RegistroTDA : usa
    Main ..> RegistroEstudiantes : instancia
    Main ..> Estudiante : instancia
```

## Lectura del diagrama

| Relacion | Que representa |
|---|---|
| `RegistroTDA <|.. RegistroEstudiantes` | **Contrato del TDA.** Java: interfaz. C++: clase abstracta con metodos virtuales puros. |
| `RegistroEstudiantes o-- Estudiante` | **Agregacion.** Java: `Estudiante[]`. C++: `Estudiante**` (arreglo de punteros), porque `id` es `const` y no hay constructor por defecto. |
| `Main ..> RegistroEstudiantes` y `Main ..> Estudiante` | **Instanciacion.** Java: `new`. C++: el TDA se crea en la pila; cada `Estudiante` se copia al arreglo con `new`. |
| `Main ..> RegistroTDA` | El menu trabaja contra el contrato, no contra detalles del arreglo. |
| Atributos `-` | **Encapsulamiento.** Todos los campos son `private`. `id` no se modifica despues de crear el objeto. |

## TDA estatico con CRUD

| Operacion | Metodo | Donde esta |
|---|---|---|
| Create | `registrar(Estudiante)` | inserta en `estudiantes[cantidad]` y suma `cantidad` |
| Read | `listar()`, `buscarPorId(id)` | recorren solo `0 .. cantidad-1` |
| Update | `modificar(...)` | busca por id y llama `actualizarDatos()` |
| Delete | `eliminar(id)` | desplaza a la izquierda y deja `null` / `nullptr` al final |

`capacidad` no cambia. `cantidad` sube al registrar y baja al eliminar. Por eso el arreglo
no se recorre completo y, tras un borrado, no quedan huecos intermedios.

## Equivalencia Java / C++

| Concepto | Java | C++ |
|---|---|---|
| Contrato del TDA | `interface RegistroTDA` | clase abstracta `RegistroTDA` (`virtual ... = 0`) |
| Implementacion | `implements RegistroTDA` | `: public RegistroTDA` |
| Arreglo estatico | `Estudiante[] estudiantes` | `Estudiante** estudiantes` |
| Ausencia de dato | `null` | `nullptr` |
| Validacion | `IllegalArgumentException` | `std::invalid_argument` |
| Archivos | un `.java` por clase | un `.cpp` por clase, sin `.h`, con `#ifndef` |

## Responsabilidades

| Clase | Paquete / carpeta | Responsabilidad |
|---|---|---|
| `Estudiante` | `modelo` | Datos del estudiante y validacion de id, nombre, edad y promedio. |
| `RegistroTDA` | `negocio` | Contrato CRUD del TDA. |
| `RegistroEstudiantes` | `negocio` | TDA: arreglo estatico, `cantidad`, `capacidad` e invariantes (id unico, sin huecos). |
| `Main` | `app` | Menu de consola e instanciacion de objetos. |
