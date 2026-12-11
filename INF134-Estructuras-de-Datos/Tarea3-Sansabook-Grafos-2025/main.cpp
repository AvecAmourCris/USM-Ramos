#include <iostream>
#include <fstream>
#include <string>
#include "tGrafo.h"

using namespace std;

void cargarGrafo(tGrafo*& grafo);
void menu(tGrafo* grafo);
void limpiarBuffer(); 
void pausar();

typedef int tVertice;

void sugerirAmigos(tGrafo* G, int id) {
    cout << "\n>> Analizando red de usuario " << id << "..." << endl;

    int n = G->nVertex();
    int* dist = new int[n];
    bool* amigoDirecto = new bool[n];

    for (int i = 0; i < n; i++) {
        dist[i] = -1;         // -1 = no visitado.
        amigoDirecto[i] = false;
    }

    // --- marcar amigos directos de id ---
    for (tVertice v = G->first(id); v != n; v = G->next(id, v)) {
        amigoDirecto[v] = true;
    }

    // --- BFS limitado a distancia 2 ---
    int* cola = new int[n];
    int frente = 0, fin = 0;

    dist[id] = 0;
    cola[fin++] = id;

    while (frente < fin) {
        int u = cola[frente++];

        if (dist[u] == 2) continue;  // no seguimos más allá de 2.

        for (tVertice v = G->first(u); v != n; v = G->next(u, v)) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                cola[fin++] = v;
            }
        }
    }

    // --- recolectar sugerencias ----
    bool haySugerencias = false;
    cout << "   Sugerencias (amigos de amigos a distancia 2): { ";

    for (int v = 0; v < n; v++) {
        if (v == id) continue;
        if (dist[v] == 2 && !amigoDirecto[v]) {
            if (haySugerencias) cout << ", ";
            cout << v;
            haySugerencias = true;
        }
    }

    if (!haySugerencias) {
        cout << "}" << endl;
        cout << "   No hay sugerencias de nuevos amigos para este usuario." << endl;
    } else {
        cout << " }" << endl;
    }

    delete[] dist;
    delete[] amigoDirecto;
    delete[] cola;
}


void usuarioMasPopular(tGrafo* G) {
    cout << "\n>> Buscando al usuario mas popular..." << endl;

    int n = G->nVertex();
    int mejorId = -1;
    int mejorGrado = -1;

    for (int v = 0; v < n; v++) {
        int grado = 0;
        for (tVertice w = G->first(v); w != n; w = G->next(v, w)) {
            grado++;
        }

        if (grado > mejorGrado) {
            mejorGrado = grado;
            mejorId = v;
        }
    }

    if (mejorId == -1) {
        cout << "   No hay usuarios en la red." << endl;
    } else {
        cout << "   Usuario mas popular: " << mejorId 
             << " con " << mejorGrado << " amigos directos." << endl;
    }
}


void contarComunidades(tGrafo* G) {
    cout << "\n>> Analizando comunidades..." << endl;

    int n = G->nVertex();
    bool* visitado = new bool[n];
    for (int i = 0; i < n; i++) visitado[i] = false;

    int componentes = 0;
    int* cola = new int[n];

    for (int i = 0; i < n; i++) {
        if (!visitado[i]) {
            componentes++;

            // BFS desde i
            int frente = 0, fin = 0;
            cola[fin++] = i;
            visitado[i] = true;

            while (frente < fin) {
                int u = cola[frente++];

                for (tVertice v = G->first(u); v != n; v = G->next(u, v)) {
                    if (!visitado[v]) {
                        visitado[v] = true;
                        cola[fin++] = v;
                    }
                }
            }
        }
    }

    cout << "   Numero de comunidades (componentes conexas): "
         << componentes << endl;

    delete[] visitado;
    delete[] cola;
}

void calcularInfluencia(tGrafo* G, int id) {
    cout << "\n>> Calculando influencia de usuario " << id << "..." << endl;

    int n = G->nVertex();
    int* dist = new int[n];

    for (int i = 0; i < n; i++) dist[i] = -1;

    int* cola = new int[n];
    int frente = 0, fin = 0;

    dist[id] = 0;
    cola[fin++] = id;

    while (frente < fin) {
        int u = cola[frente++];

        if (dist[u] == 2) continue;  // no avanzamos más

        for (tVertice v = G->first(u); v != n; v = G->next(u, v)) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                cola[fin++] = v;
            }
        }
    }

    int influencia = 0;
    cout << "   Usuarios alcanzados (distancia 1 o 2): { ";
    bool hay = false;

    for (int v = 0; v < n; v++) {
        if (v == id) continue;
        if (dist[v] == 1 || dist[v] == 2) {
            influencia++;
            if (hay) cout << ", ";
            cout << v;
            hay = true;
        }
    }

    cout << " }" << endl;
    cout << "   Influencia total: " << influencia << " usuarios alcanzables." << endl;

    delete[] dist;
    delete[] cola;
}


int contarComunidadesIgnorando(tGrafo* G, int ignorar) {
    int n = G->nVertex();
    bool* visitado = new bool[n];
    for (int i = 0; i < n; i++) {
        visitado[i] = false;
    }

    int* cola = new int[n];
    int componentes = 0;

    for (int i = 0; i < n; i++) {
        if (ignorar != -1 && i == ignorar) continue; // saltamos el nodo eliminado
        if (!visitado[i]) {
            componentes++;

            // BFS desde i
            int frente = 0, fin = 0;
            cola[fin++] = i;
            visitado[i] = true;

            while (frente < fin) {
                int u = cola[frente++];

                for (tVertice v = G->first(u); v != n; v = G->next(u, v)) {
                    if (ignorar != -1 && v == ignorar) continue; // no pasamos por el eliminado
                    if (!visitado[v]) {
                        visitado[v] = true;
                        cola[fin++] = v;
                    }
                }
            }
        }
    }

    delete[] visitado;
    delete[] cola;
    return componentes;
}

void encontrarPuentes(tGrafo* G) {
    cout << "\n>> Buscando nodos puente..." << endl;
    int n = G->nVertex();

    // Comunidades originales SIN eliminar a nadie
    int comunidadesOriginal = contarComunidadesIgnorando(G, -1);

    bool hay = false;
    cout << "   Nodos puente: { ";

    for (int i = 0; i < n; i++) {
        // Contar comunidades si "sacamos" el nodo i
        int comunidadesSinI = contarComunidadesIgnorando(G, i);

        if (comunidadesSinI > comunidadesOriginal) {
            if (hay) cout << ", ";
            cout << i;
            hay = true;
        }
    }

    cout << " }" << endl;

    if (!hay) {
        cout << "   No se encontraron nodos cuyo borrado aumente el numero de comunidades." << endl;
    }
}


// --- Utilidades ---

void limpiarBuffer() {
    string basura;
    getline(cin, basura);
}

bool leerEntero(const string& mensaje, int& valor) {
    cout << mensaje;
    cin >> valor;

    if (!cin) {
        cin.clear();      // limpia el estado de error
        limpiarBuffer();  // tira el resto de la línea
        cout << "[!] Entrada no valida. Debe ser un numero entero." << endl;
        return false;
    }

    limpiarBuffer(); // limpia el salto de linea
    return true;
}


void pausar() {
    cout << "\n[Enter] para volver al menu...";
    string dummy;
    getline(cin, dummy);
}

void cargarGrafo(tGrafo*& grafo) {
    ifstream archivo("datos.txt");
    
    if (!archivo.is_open()) {
        cout << "[ERROR] Archivo 'datos.txt' no encontrado." << endl;
        return;
    }

    int n, m;
    bool cargaExitosa = false;

    // Intentamos leer N
    if (archivo >> n) {
        grafo = new tGrafo(n);
        
        // Intentamos leer M
        if (archivo >> m) {
            int u, v;
            int leidos = 0;
            bool errorDatos = false;

            while (leidos < m && !errorDatos) {
                if (archivo >> u >> v) {
                    grafo->setEdge(u, v);
                    leidos++;
                } else {
                    errorDatos = true;
                }
            }

            if (!errorDatos) {
                cout << "[OK] Red cargada: " << n << " usuarios | " << m << " conexiones." << endl;
                cargaExitosa = true;
            } else {
                cout << "[ERROR] Datos corruptos en el archivo." << endl;
            }
        } else {
            cout << "[ERROR] No se pudo leer la cantidad de aristas." << endl;
        }
    } else {
        cout << "[ERROR] No se pudo leer la cantidad de nodos." << endl;
    }

    if (!cargaExitosa) {
        if (grafo != nullptr) {
            delete grafo;
            grafo = nullptr;
        }
    }

    archivo.close();
    // Pausa breve para que el usuario vea el estado de carga
    if (cargaExitosa) pausar();
}

void menu(tGrafo* grafo) {
    int opcion = -1;
    int idUsuario;
    bool activo = true; 

    while (activo) {
        // Limpiamos pantalla visualmente (truco simple de consola)
        // cout << string(50, '\n'); // Descomenta si quieres "borrar" pantalla

        cout << "\n========= PANEL DE CONTROL =========" << endl;
        cout << " 1. Ver estado de la red" << endl;
        cout << " 2. Encontrar Influencer (Mas Popular)" << endl;
        cout << " 3. Sugerir nuevas amistades" << endl;
        cout << " 4. Analisis de Comunidades" << endl;
        cout << " 5. Calcular Influencia individual" << endl;
        cout << " 6. Detectar Puentes (Puntos criticos)" << endl;
        cout << " 0. Salir" << endl;
        cout << "====================================" << endl;
        cout << "> Seleccione opcion: ";
        
        cin >> opcion;

        if (!cin) {
            cout << "\n[!] Entrada no valida." << endl;
            cin.clear();
            limpiarBuffer();
            opcion = -1; 
            pausar();
        } else {
            limpiarBuffer(); // Consumir el salto de linea del numero

            if (opcion == 1) {
                cout << "\n--- ESTADO ACTUAL DE LA RED ---" << endl;
                grafo->print();
                pausar();
            }
            else if (opcion == 2) {
                usuarioMasPopular(grafo);
                pausar();
            }
            else if (opcion == 3) {
                if (!leerEntero("ID Usuario: ", idUsuario)) {
                    // ya se mostró el mensaje de error dentro de leerEntero
                } else if (idUsuario >= 0 && idUsuario < grafo->nVertex()) {
                    sugerirAmigos(grafo, idUsuario);
                } else {
                    cout << "[!] Usuario no encontrado." << endl;
                }

                pausar();
            }
            else if (opcion == 4) {
                contarComunidades(grafo);
                pausar();
            }
            else if (opcion == 5) {
                if (!leerEntero("ID Usuario: ", idUsuario)) {
                    // nada, solo volvemos al menu
                } else if (idUsuario >= 0 && idUsuario < grafo->nVertex()) {
                    calcularInfluencia(grafo, idUsuario);
                } else {
                    cout << "[!] Usuario no encontrado." << endl;
                }
                
                pausar();
            }
            else if (opcion == 6) {
                encontrarPuentes(grafo);
                pausar();
            }
            else if (opcion == 0) {
                activo = false; // Salida limpia
            }
            else {
                cout << "\n[!] Opcion desconocida." << endl;
                pausar();
            }
        }
    }
}

int main() {
    tGrafo* grafo = nullptr;

    cout << "\n--------------------------------" << endl;
    cout << "       S A N S A B O O K        " << endl;
    cout << "--------------------------------" << endl;

    // 1. Carga inicial
    cargarGrafo(grafo);

    if (grafo == nullptr) {
        cout << "[FATAL] No se pudo iniciar el sistema." << endl;
        return 1; 
    }

    // 2. Ejecucion del menu
    menu(grafo);

    // 3. Cierre
    delete grafo;
    cout << "\n FIN" << endl;
    
    return 0;
}
