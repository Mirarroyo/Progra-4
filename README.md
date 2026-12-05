# # Sistema de Control y Análisis de Tiempos de Natación

Este programa es la simulación de una plataforma de gestión deportiva para un equipo representativo de natación con las funciones esenciales que puede realizar tanto un **Entrenador** como un **Nadador**.

Por un lado, el **Nadador** puede consultar el catálogo general de marcas registradas en los 4 estilos oficiales (**Libre, Dorso, Pecho y Mariposa**) y distancias de **50m, 100m y 200m**, visualizar rankings ordenados de menor a mayor tiempo y llevar el seguimiento de sus registros.

Por otro lado, el **Entrenador** puede registrar nuevas marcas validando que los IDs sean únicos, consultar tiempos ordenados por prueba o distancia, deshacer los últimos registros agregados mediante una pila de historial y eliminar registros obsoletos de la lista persistente en archivo `.csv`.

---

## SICT0302: Toma Decisiones
### Justificación de las Estructuras de Datos y del Algoritmo de Ordenamiento

#### Algoritmo de Ordenamiento: Merge Sort [$O(n \log n)$]
El algoritmo está presente al generar los rankings ordenados de menor a mayor tiempo y al agrupar las marcas por distancia. A medida que avanza una temporada competitiva, la cantidad de tiempos registrados por los atletas crece continuamente. Seleccioné **Merge Sort** frente a algoritmos cuadráticos ($O(n^2)$) porque garantiza un tiempo de ejecución predecible de $O(n \log n)$ en el mejor, promedio y peor caso, además de ser un algoritmo **estable** que conserva el orden previo cuando dos nadadores empatan en centésimas de segundo.

#### Lista Ligada (`List<RegistroCSV>`) [$O(n)$]
La lista ligada dinámica se encarga de almacenar los registros cargados desde el archivo externo `tiempos_natacion.csv`. Elegí esta estructura porque permite crecer dinámicamente sin un límite rígido de memoria estática y facilita la eliminación por índice (`deleteAt`) cuando el entrenador requiere depurar registros erróneos de la sesión.

#### Pila (`StackVector<Nadador*>`) [$O(1)$]
La pila guarda las referencias a los registros más recientes bajo una política **LIFO** (*Last-In, First-Out*). Elegí esta estructura porque permite implementar una función de "Deshacer" (*Undo*) en tiempo constante $O(1)$ para revertir los últimos tiempos capturados durante un entrenamiento sin tener que buscar en todo el arreglo.

#### Contenedor Polimórfico (`Equipo`) [$O(1)$ inserción / $O(n)$ recorrido]
Administra apuntadores a la clase base abstracta `Nadador` (`Libre`, `Dorso`, `Pecho`, `Mariposa`), permitiendo aplicar polimorfismo para desplegar métricas técnicas específicas de cada estilo (brazadas por minuto, patadas subacuáticas, deslizamiento y ciclos de respiración).

---

### Tabla de Complejidad por Función

| Función | Complejidad Temporal Promedio | Complejidad Temporal Peor Caso | Complejidad Espacial |
| :--- | :--- | :--- | :--- |
| Cargar registros desde CSV (`readFromCSV`) | $O(n)$ | $O(n)$ | $O(n)$ |
| Agregar nueva marca (`Equipo::agrega`) | $O(1)$ | $O(1)$ | $O(1)$ |
| Validar ID único (`Equipo::existeId`) | $O(n)$ | $O(n)$ | $O(1)$ |
| Apilar / Deshacer registro (`StackVector::push` / `pop`) | $O(1)$ | $O(1)$ | $O(1)$ |
| Ordenar tiempos o distancias (`Sorts::ordenaMerge`) | $O(n \log n)$ | $O(n \log n)$ | $O(n)$ |
| Desplegar ranking ordenado | $O(n^2)$ | $O(n^2)$ | $O(1)$ |
| Insertar en lista ligada (`List::insertion`) | $O(n)$ | $O(n)$ | $O(1)$ |
| Eliminar de lista ligada (`List::deleteAt`) | $O(n)$ | $O(n)$ | $O(1)$ |
| Guardar registro en CSV (`writeToCSV`) | $O(1)$ por registro | $O(n)$ lote | $O(1)$ |
| Validaciones de entrada en consola | $O(1)$ por intento | $O(1)$ por intento | $O(1)$ |

---

### Complejidad Total del Programa

* **Complejidad temporal total:** Considerando la carga inicial desde `tiempos_natacion.csv`, la verificación de IDs únicos, el ordenamiento mediante **Merge Sort** ($O(n \log n)$) y el emparejamiento de impresión en consola, la complejidad temporal dominante del programa es de **$O(n \log n)$** para el proceso de ordenamiento y **$O(n^2)$** en el peor caso de despliegue emparejado.
* **Complejidad espacial total:** El programa almacena $n$ registros en memoria dinámica dentro de los nodos de `List<RegistroCSV>`, el arreglo de apuntadores polimórficos `Equipo`, la pila `StackVector` y los subarreglos auxiliares de `Merge Sort`. Por lo tanto, la complejidad espacial total es de **$O(n)$**.
   **Complejidad total: **$O(n^2)$** 
---

## SICT0301: Evalúa los Componentes

### Complejidad de mis estructuras de datos y algoritmos:

#### Lista Simplemente Ligada (`list.h`)
* **Insertar al final (`insertion`):** $O(n)$ (recorre los punteros `next` hasta el último nodo).
* **Eliminar por índice (`deleteAt`):** $O(n)$ (avanza hasta `index - 1` para reenlazar y liberar memoria).
* **Recorrido e impresión (`toString`):** $O(n)$.
* **Espacial:** $O(n)$.

#### Pila basada en Arreglo (`stack.h`)
* **Apilar (`push`), Desapilar (`pop`), Consultar cima (`top`):** $O(1)$.
* **Espacial:** $O(n)$.

#### Algoritmo de Ordenamiento (`sorts.h`)
* **Merge Sort (`ordenaMerge`):** $O(n \log n)$ en mejor, promedio y peor caso; complejidad espacial $O(n)$.

---

## SICT0303: Implementa Acciones Científicas

### Arquitectura Modular del Proyecto
El proyecto está organizado en seis archivos de cabecera principales y un programa controlador:
* **`nadador.h`:** Define la clase base abstracta `Nadador` y las clases derivadas polimórficas `Libre`, `Dorso`, `Pecho` y `Mariposa`.
* **`equipo.h`:** Administra la colección polimórfica de marcas, validación de IDs únicos y despliegue en consola.
* **`registro_csv.h`:** Implementa la serialización y deserialización (`fromCSV`, `toCSV`, `readFromCSV`, `writeToCSV`) para persistencia en `tiempos_natacion.csv`.
* **`list.h`:** Implementa una lista simplemente ligada genérica con plantillas (`template <class T>`) y gestión explícita de memoria dinámica.
* **`stack.h`:** Implementa una pila (`StackVector<T>`) para gestionar el historial de inserciones recientes.
* **`sorts.h`:** Implementa el algoritmo `Merge Sort` para ordenar tiempos y distancias de forma eficiente.
* **`main.cpp`:** Controla el flujo interactivo del sistema con validación defensiva de entradas para evitar bucles infinitos ante errores de captura.

### Cómo Compilar y Ejecutar
```bash
g++ -std=c++17 main.cpp -o natacion
./natacion
