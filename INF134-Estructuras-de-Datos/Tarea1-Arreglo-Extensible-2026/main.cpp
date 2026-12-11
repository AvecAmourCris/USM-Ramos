#include <iostream>
#include <fstream>
#include <string>
#include "tda.h"

/* ****
 * Función leerArchivo
 ******
 * Lee un archivo de texto con valores enteros, uno por línea,
 * y los agrega al arreglo extensible. La lectura se detiene
 * al encontrar el valor -1.
 ******
 * Input:
 * std::string nombreArchivo : nombre del archivo a leer
 * arr_extensible& A         : arreglo donde se cargarán los datos
 ******
 * Returns:
 * bool, true si el archivo se abrió correctamente, false si no
 **** */
bool leerArchivo(std::string nombreArchivo, arr_extensible& A) {
    std::ifstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        std::cerr << "Error: no se pudo abrir el archivo " << nombreArchivo << std::endl;
        return false;
    }

    int valor;
    while (archivo >> valor && valor != -1) {
        A.append(valor);
    }

    archivo.close();
    return true;
}

/* ****
 * Función mostrarMenu
 ******
 * Muestra las opciones disponibles del menú interactivo al usuario.
 ******
 * Input: (ninguno)
 ******
 * Returns: (ninguno)
 **** */
void mostrarMenu() {
    std::cout << "\n===================================" << std::endl;
    std::cout << "        ARREGLO EXTENSIBLE         " << std::endl;
    std::cout << "===================================" << std::endl;
    std::cout << "1. Ver elemento" << std::endl;
    std::cout << "2. Modificar elemento" << std::endl;
    std::cout << "3. Agregar elemento" << std::endl;
    std::cout << "4. Eliminar ultimo elemento" << std::endl;
    std::cout << "5. Ver tamaño del arreglo" << std::endl;
    std::cout << "6. Salir" << std::endl;
    std::cout << "Ingrese una opcion: ";
}

/* ****
 * Función main
 ******
 * Punto de entrada del programa. Carga los datos desde el archivo
 * datos.txt y despliega un menú interactivo para operar sobre el
 * arreglo extensible hasta que el usuario decida salir.
 ******
 * Input: (ninguno)
 ******
 * Returns:
 * int, 0 si la ejecución fue exitosa
 **** */
int main() {
    arr_extensible A;

    if (!leerArchivo("datos.txt", A)) {
        return 1;
    }

    std::cout << "Datos cargados correctamente. Elementos: " << A.size() << std::endl;

    int opcion;
    do {
        mostrarMenu();
        std::cin >> opcion;

        if (opcion == 1) {
            unsigned long indice;
            std::cout << "Ingrese el indice: ";
            std::cin >> indice;
            std::cout << "Valor en A[" << indice << "]: " << A.getValue(indice) << std::endl;

        } else if (opcion == 2) {
            unsigned long indice;
            int valor;
            std::cout << "Ingrese el indice: ";
            std::cin >> indice;
            std::cout << "Ingrese el nuevo valor: ";
            std::cin >> valor;
            if (A.setValue(indice, valor)) {
                std::cout << "Valor modificado correctamente." << std::endl;
            } else {
                std::cout << "Indice fuera de rango, no se realizo ninguna modificacion." << std::endl;
            }

        } else if (opcion == 3) {
            int valor;
            std::cout << "Ingrese el valor a agregar: ";
            std::cin >> valor;
            A.append(valor);
            std::cout << "Elemento agregado. Tamaño actual: " << A.size() << std::endl;

        } else if (opcion == 4) {
            if (A.size() == 0) {
                std::cout << "El arreglo esta vacio, no hay elementos que eliminar." << std::endl;
            } else {
                A.remove();
                std::cout << "Ultimo elemento eliminado. Tamaño actual: " << A.size() << std::endl;
            }

        } else if (opcion == 5) {
            std::cout << "Tamaño del arreglo: " << A.size() << std::endl;

        } else if (opcion == 6) {
            std::cout << "Saliendo del programa." << std::endl;

        } else {
            std::cout << "Opcion invalida, intente nuevamente." << std::endl;
        }

    } while (opcion != 6);

    return 0;
}
