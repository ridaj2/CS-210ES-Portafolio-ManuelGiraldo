# Portafolio Académico — CS-210ES Lenguajes de Programación (SNHU)

**Autor:** Manuel Giraldo  
**Curso:** CS-210ES Lenguajes de Programación  
**Institución:** Southern New Hampshire University (SNHU)  
**Fecha:** Diciembre de 2026  

---

## Proyecto Seleccionado: Rastreador de Artículos para Corner Grocer (Proyecto III)

Este repositorio contiene el código fuente y los archivos de datos del **Proyecto III: Sistema de Seguimiento de Artículos para Corner Grocer**, desarrollado en C++:

* `main.cpp` — Menú interactivo de 4 opciones y validación de entradas del usuario.
* `RastreadorComestibles.h` — Declaración e interfaz pública/privada de la clase `RastreadorComestibles`.
* `RastreadorComestibles.cpp` — Implementación de lectura/escritura de archivos, conteo con `std::map` e impresión de histograma.
* `CS210_Project_Three_Input_File.txt` — Archivo de entrada con el registro cronológico de compras del día.
* `frequency.dat` — Archivo de respaldo generado automáticamente al iniciar el programa.

---

## Reflexión del Proyecto

### 1. Resuma el Proyecto final y qué problema estaba resolviendo.
El proyecto consiste en un sistema de seguimiento de artículos en C++ diseñado para **Corner Grocer**, una tienda que necesitaba analizar sus registros diarios de ventas almacenados en un archivo de texto plano (`CS210_Project_Three_Input_File.txt`). El problema principal era transformar una lista cronológica desordenada de productos en información estructurada y accionable para reorganizar la sección de comestibles. La aplicación lee el archivo automáticamente, genera un respaldo en `frequency.dat` sin intervención del usuario y ofrece un menú interactivo para consultar la frecuencia de un producto específico, listar todos los artículos con su conteo numérico y visualizar un histograma basado en texto.

### 2. ¿Qué hizo particularmente bien?
Logré estructurar la solución bajo una arquitectura modular orientada a objetos, separando la declaración de la clase (`RastreadorComestibles.h`), su implementación (`RastreadorComestibles.cpp`) y la orquestación del menú (`main.cpp`). Además, implementé el contenedor asociativo `std::map<std::string, int>` para agrupar y contar los artículos de forma ordenada y eficiente en tiempo $O(\log n)$, añadí normalización de texto para que las búsquedas funcionen sin importar si el usuario escribe en mayúsculas o minúsculas (*case-insensitive*), e incluí validación de entradas en el menú para evitar bloqueos cuando se ingresan letras o números fuera de rango.

### 3. ¿Dónde podría mejorar su código? ¿Cómo estas mejoras harían que el código fuera más eficiente, seguro, entre otros?
El código podría mejorarse en tres frentes concretos:
* **Estructuras y rendimiento:** Para catálogos muy extensos donde el orden alfabético no sea estrictamente necesario durante el conteo, usar `std::unordered_map` reduciría el tiempo promedio de inserción y búsqueda a $O(1)$.
* **Validación y seguridad de archivos:** Incorporar verificación de integridad sobre el archivo de entrada (por ejemplo, ignorar caracteres especiales o manejar rutas configurables mediante argumentos de línea de comandos) y emplear excepciones controladas para reportar fallos de lectura/escritura con mayor precisión.
* **Pruebas automatizadas:** Agregar un conjunto de pruebas unitarias (por ejemplo, con Google Test o Catch2) para validar automáticamente los conteos, los casos de artículos inexistentes y la normalización de cadenas ante cada cambio.

### 4. ¿Qué partes del código le resultaron más difíciles de escribir y cómo lo superó? ¿Qué herramientas o recursos agregará a su red de apoyo?
La parte que requirió mayor cuidado fue el manejo robusto del flujo de entrada (`std::cin`) combinado con `std::getline()`, ya que dejar saltos de línea pendientes en el búfer provocaba lecturas vacías o ciclos infinitos cuando el usuario ingresaba datos inválidos en el menú. También exigió atención diseñar la normalización segura de caracteres con `std::toupper`/`std::tolower` usando `static_cast<unsigned char>` para evitar comportamientos indefinidos. Lo superé aplicando `std::cin.clear()` junto con `std::cin.ignore()`, probando sistemáticamente entradas erróneas en consola y apoyándome en la documentación técnica de **cppreference.com** y **Microsoft Learn**, recursos que mantendré en mi red de apoyo junto con las guías de estilo de Chromium C++ y la práctica continua en Visual Studio Code y GitHub Codespaces.

### 5. ¿Qué habilidades de este Proyecto final en particular puede usar en otros proyectos o cursos?
Las habilidades transferibles más valiosas son:
* El diseño modular y encapsulado de clases en C++ separando archivos de encabezado (`.h`) e implementación (`.cpp`).
* El uso práctico de contenedores de la STL (`std::map`) y flujos de entrada/salida de archivos (`std::ifstream` y `std::ofstream`).
* La validación defensiva de entradas de usuario y el control de errores en tiempo de ejecución.
* El flujo de trabajo con control de versiones en GitHub para documentar y presentar proyectos técnicos de forma profesional.

### 6. ¿Cómo hizo que este programa fuera mantenible, legible y adaptable?
Apliqué convenciones de nomenclatura descriptivas en funciones, clases y variables (por ejemplo, `obtenerFrecuenciaArticulo`, `guardarRespaldoFrecuencias`, `frecuenciasArticulos`), mantuve cada función enfocada en una sola responsabilidad clara y documenté los bloques principales con comentarios breves y útiles. Además, pasar las rutas de archivo como parámetros en el constructor de `RastreadorComestibles` permite reutilizar la clase con otros conjuntos de datos sin modificar su lógica interna, facilitando su mantenimiento y adaptación futura.
