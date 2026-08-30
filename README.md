# TDA-RegistroEstudiantes

## Descripcion

TDA Registro de Estudiantes: arreglo estatico con operaciones CRUD, desarrollado en **Java** y **C++**.

Menu de la aplicacion:

```
1. Registrar estudiante
2. Listar estudiantes
3. Buscar estudiante
4. Modificar estudiante
5. Eliminar estudiante
0. Salir
```

Casos de prueba a cubrir:

- Registrar a todos los estudiantes de 3B.
- Intentar registrar un ID repetido.
- Buscar un estudiante existente y otro inexistente.
- Modificar el promedio de un estudiante.
- Eliminar al estudiante ubicado en la mitad.
- Comprobar que el arreglo no tenga espacios intermedios tras eliminar.
- Documentar por que se utiliza `cantidad` ademas del tamano del arreglo.

El informe debe detallar la metodologia vista en clase y describir en que
parte del codigo esta implementado el TDA estatico con CRUD.

### Donde esta el TDA estatico con CRUD

- Java: `Java/src/negocio/RegistroEstudiantes.java` (`Estudiante[]`)
- C++: `CPP/negocio/RegistroEstudiantes.cpp` (`Estudiante**`)

En ambos:

- arreglo fijo de tamano `capacidad`
- contador `cantidad` (posiciones ocupadas)
- **C**reate: `registrar`
- **R**ead: `listar` y `buscarPorId`
- **U**pdate: `modificar`
- **D**elete: `eliminar` (compacta el arreglo para no dejar huecos)

`capacidad` es el tamano fisico (invariante). `cantidad` indica hasta donde hay datos
reales, para no leer celdas vacias ni recortar el arreglo.

En C++ el contrato `RegistroTDA` es una clase abstracta (C++ no tiene `interface`).
El menu usa `RegistroTDA&` sobre un `RegistroEstudiantes` creado en la pila.

## Estructura del proyecto

Arquitectura en 3 paquetes/carpetas:

- `Java/src/modelo/`   -> clase de dominio `Estudiante`
- `Java/src/negocio/`  -> interfaz `RegistroTDA` y TDA `RegistroEstudiantes`
- `Java/src/app/`      -> `Main` (menu y punto de entrada)
- `CPP/modelo/`        -> `Estudiante.cpp`
- `CPP/negocio/`       -> `RegistroTDA.cpp` (clase abstracta) y `RegistroEstudiantes.cpp`
- `CPP/app/`           -> `main.cpp`

En Java los paquetes son `estudiante.modelo`, `estudiante.negocio` y `estudiante.app`.
En C++ no hay paquetes ni archivos `.h`: cada clase va en un `.cpp` con guardas `#ifndef`
y se incluye en cadena. Solo se compila `app/main.cpp`.

## Diagrama de clases

Ver `diagramas/diagrama-clases.md`

## Como ejecutar

### Java

Desde la carpeta `Java`:

```bash
javac -encoding UTF-8 -d bin src/modelo/*.java src/negocio/*.java src/app/*.java
java -cp bin estudiante.app.Main
```

En PowerShell (Windows), desde la carpeta `Java`:

```powershell
javac -encoding UTF-8 -d bin src/modelo/*.java src/negocio/*.java src/app/*.java
java -cp bin estudiante.app.Main
```

La capacidad se define en `Main` (`new RegistroEstudiantes(28)`), el tamano exacto
del paralelo 3B.

### C++

Desde la carpeta `CPP` (solo se compila `app/main.cpp`):

```bash
g++ -std=c++11 app/main.cpp -o programa
./programa
```

En PowerShell (Windows), con el `g++` de Dev-C++:

```powershell
& "C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe" -std=c++11 app\main.cpp -o programa.exe
.\programa.exe
```

Si el compilador es mas reciente, tambien sirve `-std=c++17`. Dev-C++ 4.9.2 no reconoce `c++17`.

La capacidad se define en `main.cpp` (`RegistroEstudiantes registroImpl(28)`).

## Autor

Chico Yunda Juan Carlos
