

#include <iostream>
#include <cstdlib>

class arr_extensible {
private:
    int* B;
    unsigned long elementos;
    unsigned long capacidadreal;

public:

    arr_extensible();
    arr_extensible(unsigned long n);
    arr_extensible(unsigned long n, int v);
    ~arr_extensible();

    bool setValue(unsigned long i, int v);
    int getValue(unsigned long i);
    void append(int v);
    void remove();
    unsigned long size();
};

/* ****
 * Constructor arr_extensible
 ******
 * Crea un arreglo extensible vacío sin componentes.
 ******
 * Input: (ninguno)
 ******
 * Returns:
 * arr_extensible, objeto inicializado vacío
 **** */
arr_extensible::arr_extensible() {
    elementos = 0;
    capacidadreal = 1;
    B = new int[capacidadreal];
}

/* ****
 * Constructor arr_extensible
 ******
 * Crea un arreglo extensible de tamaño n con componentes sin inicializar.
 ******
 * Input:
 * unsigned long n : tamaño inicial del arreglo
 ******
 * Returns:
 * arr_extensible, objeto inicializado con n elementos
 **** */
arr_extensible::arr_extensible(unsigned long n) {
    elementos = n;
    unsigned long potencia = 1;
    while (potencia < n) {
        potencia = potencia * 2;
    }
    capacidadreal = potencia;
    B = new int[capacidadreal];
}

/* ****
 * Constructor arr_extensible
 ******
 * Crea un arreglo extensible de tamaño n con todas sus componentes
 * inicializadas al valor entero v.
 ******
 * Input:
 * unsigned long n : tamaño inicial del arreglo
 * int v           : valor inicial de cada componente
 ******
 * Returns:
 * arr_extensible, objeto inicializado con n elementos de valor v
 **** */
arr_extensible::arr_extensible(unsigned long n, int v) {
    elementos = n;
    unsigned long potencia = 1;
    while (potencia < n) {
        potencia = potencia * 2;
    }
    capacidadreal = potencia;
    B = new int[capacidadreal];
    for (unsigned long j = 0; j < elementos; j++) {
        B[j] = v;
    }
}

/* ****
 * Destructor ~arr_extensible
 ******
 * Libera la memoria dinámica utilizada por el arreglo base B.
 ******
 * Input: (ninguno)
 ******
 * Returns: (ninguno)
 **** */
arr_extensible::~arr_extensible() {
    delete[] B;
}

/* ****
 * Función setValue
 ******
 * Asigna el valor entero v a la posición i del arreglo extensible A.
 * Si i está fuera del rango válido [0, n-1], no realiza ninguna
 * operación y retorna false.
 ******
 * Input:
 * unsigned long i : índice de la posición a modificar
 * int v           : valor entero a asignar en la posición i
 ******
 * Returns:
 * bool, true si la asignación fue exitosa, false si i >= n
 **** */
bool arr_extensible::setValue(unsigned long i, int v) {
    if (i >= elementos) {
        return false;
    }
    B[i] = v;
    return true;
}

/* ****
 * Función getValue
 ******
 * Retorna el valor entero almacenado en la posición i del arreglo
 * extensible A. Si i está fuera del rango válido [0, n-1], imprime
 * un mensaje de error en cerr y finaliza la ejecución con exit(1).
 ******
 * Input:
 * unsigned long i : índice de la posición a consultar
 ******
 * Returns:
 * int, valor almacenado en A[i]
 **** */
int arr_extensible::getValue(unsigned long i) {
    if (i >= elementos) {
        std::cerr << "Error de acceso al arreglo" << std::endl;
        exit(1);
    }
    return B[i];
}

/* ****
 * Función append
 ******
 * Agrega el valor entero v al final del arreglo extensible A.
 * Si el arreglo base B está lleno, duplica su capacidad antes
 * de agregar el nuevo elemento.
 ******
 * Input:
 * int v : valor entero a agregar al final del arreglo
 ******
 * Returns: (ninguno)
 **** */
void arr_extensible::append(int v) {
    if (elementos == capacidadreal) {
        capacidadreal = capacidadreal * 2;
        int* temp = new int[capacidadreal];
        for (unsigned long i = 0; i < elementos; i++) {
            temp[i] = B[i];
        }
        delete[] B;
        B = temp;
    }
    B[elementos] = v;
    elementos++;
}

/* ****
 * Función remove
 ******
 * Elimina el último elemento del arreglo extensible A.
 * Si tras eliminar el elemento el arreglo queda con capacidadreal/4
 * o menos elementos, reduce a la mitad la capacidad del arreglo base B.
 ******
 * Input: (ninguno)
 ******
 * Returns: (ninguno)
 **** */
void arr_extensible::remove() {
    if (elementos == 0) {
        return;
    }
    elementos--;
    if (elementos <= capacidadreal / 4 && capacidadreal > 1) {
        capacidadreal = capacidadreal / 2;
        int* temp = new int[capacidadreal];
        for (unsigned long i = 0; i < elementos; i++) {
            temp[i] = B[i];
        }
        delete[] B;
        B = temp;
    }
}

/* ****
 * Función size
 ******
 * Retorna la cantidad actual de elementos del arreglo extensible A.
 ******
 * Input: (ninguno)
 ******
 * Returns:
 * unsigned long, cantidad de elementos del arreglo
 **** */
unsigned long arr_extensible::size() {
    return elementos;
}


