# TAREA 3 — INF134 — 2025-2 — Uteau & Alarcón  
Proyecto de implementación de la red **SANSABOOK** mediante listas de adyacencia y grafos.

---

## 1. Integrantes y Roles

* Integrante 1 (Uteau): CRISTÓBAL ALONSO UTEAU GONZÁLEZ
* Integrante 2 (Alarcón): SOFÍA CATALINA ALARCÓN VELOZO
---

## 2. Características Técnicas

* **Lenguaje:** C++  
* **Estándar:** C++11  
* **Sistema Operativo de Desarrollo:** macOS y Windows  
* **Sistema Operativo de Compilación:** Linux (g++)  
* **Librerías permitidas utilizadas:**  
  - `<iostream>`  
  - `<fstream>`  
  - `<string>`  

---

## 3. Características de Funcionamiento

A continuación se describen los componentes principales del sistema y el flujo del programa para un mejor entendimiento

---

### 3.1 Estructuras de Datos

#### **`tLista`**  
Lista enlazada simple utilizada para representar la *lista de adyacencia* del grafo.  
Cada usuario contiene una lista con sus amigos directos.  
Métodos principales:  
`append`, `contains`, `moveToStart`, `next`, `getValue`, `currPos`, `length`, `erase`.

#### **`tGrafo`**  
TDA de grafo no dirigido implementado con:
- Un arreglo de listas enlazadas (`tLista* adj`)
- Un arreglo de marcas (`int* marcas`)

Funciones principales:  
`setEdge`, `isEdge`, `first`, `next`, `nVertex`, `nEdges`, `print`.

#### **`tNodo`**  
Nodo básico de la lista enlazada:  
- `info`: ID del vecino  
- `sig`: puntero al siguiente nodo  

---

### 3.2 Flujo del Programa

#### **Carga del grafo (`cargarGrafo`)**
- Abre `datos.txt`.  
- Lee:
  - Número de usuarios (`n`)
  - Número de amistades (`m`)
- Construye `tGrafo(n)`
- Inserta cada amistad `u v` usando `setEdge(u, v)`
- Maneja errores:
  - archivo inexistente  
  - datos corruptos  
  - IDs fuera de rango  

#### **Menú interactivo (`menu`)**

Opciones:

1. **Ver estado de la red**  
   Muestra todos los usuarios y sus amigos directos.

2. **Usuario más popular (Influencer)**  
   Cuenta el grado de cada usuario y muestra el de mayor número de amistades.

3. **Sugerir nuevas amistades**  
   Implementa BFS hasta distancia 2:  
   - Amigos de amigos  
   - No amigos directos  
   - No el usuario original  

4. **Análisis de comunidades**  
   BFS para contar *componentes conexas* en el grafo.

5. **Calcular influencia individual**  
   Influencia = amistades en distancia 1 y 2.

6. **Detectar puentes (puntos críticos)**  
   Usuarios cuya eliminación aumenta el número de comunidades.

#### **Validación de entrada**
- IDs se leen con `leerEntero()` para evitar errores del usuario.  
- Verificación:  
  ```cpp
  0 <= id < grafo->nVertex()

## 4. Instrucciones de compilación
### Compilar el proyecto
make

### Ejecutar el programa
make run

### Limpiar archivos generados
make clean

