// Incluye la definición de la clase MotorResolucion
#include "MotorResolucion.h"

// Importa librería algorithm de la STL
#include <algorithm>

// Permite usar elementos de la std sin escribir std::
using namespace std;

// Constructor del Motor de Resolución en el paso inicial
MotorResolucion::MotorResolucion() {
    contadorIdClausulas = 1;
    contadorPasos = 1;
}

// Agrega una cláusula a la base de hechos
void MotorResolucion::agregarClausula(Clausula c) {
    c.asignarId(contadorIdClausulas); // Se le asigna una ID dependiendo del número de cláusulas previamente creadas
    clausulas.push_back(c); // Se inserta al final del vector con todas las cláusulas

    // Verifica si la solución es la negación de la consulta o un resolvente
    if (c.obtenerOrigen() == "Negacion de la consulta" ||
        c.obtenerOrigen().find("Resolvente") != string::npos) {
        indicesSoporte.push_back(contadorIdClausulas); // Si lo es se agrega al soporte
    }
    contadorIdClausulas++; // Incrementa el ID para futuras cláusulas
}

// Verifica si la cláusula ya está en la base de conocimiento para evitar duplicados 
bool MotorResolucion::yaExiste(const Clausula& nueva) const {
    for (int i = 0; i < (int)clausulas.size(); i++) { // Recorre todas las cláusulas
        if (clausulas[i].esIgualA(nueva)) return true; // Si encuentra una coincidencia retorna verdadero
    }
    return false; // Nunca encontró una coincidencia
}

// Ordena las cláusulas de menor a mayor 
void MotorResolucion::ordenarPorTamanio(vector<Clausula>& vec) const {
    int n = (int)vec.size(); // Almacena el tamaño en una variable auxiliar 
    // Algoritmo de burbuja para ordenar ascendentemente
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            // Verifica que el tamaño sea mayor en la posición j que en la siguiente
            if (vec[j].obtenerTamanio() > vec[j + 1].obtenerTamanio()) {
                Clausula temp = vec[j]; // Asigna variable auxiliar para el valor actual
                vec[j] = vec[j + 1]; // Asigna el valor de la siguiente pos al actual
                vec[j + 1] = temp; // Reemplaza el valor de la siguiente pos por la variable auxiliar
            }
        }
    }
}

// Consulta si una cláusula identificada por ID está en el soporte usado para resolución
bool MotorResolucion::estaEnSoportePorId(int id) const {
    for (int i = 0; i < (int)indicesSoporte.size(); i++) { // Recorre todos los elementos del soporte
        if (indicesSoporte[i] == id) return true; // Retorna verdadero si hay una coincidencia
    }
    return false; // No encontro ninguna coincidencia
}

// Imprime la base de hechos
void MotorResolucion::imprimirBaseConocimiento() const {
    // Impresión de encabezado general 
    cout << "============================================" << endl;
    cout << "       BASE DE CONOCIMIENTO (CNF)           " << endl;
    cout << "============================================" << endl;
    for (int i = 0; i < (int)clausulas.size(); i++) { // Recorre todas las cláusulas
        clausulas[i].imprimir(); // Imprime la cláusula de la posición actual
    }
    cout << "============================================" << endl << endl;
}

// Genera una nueva clásula resultante de dos cláusulas con literales unificables
Clausula MotorResolucion::generarResolvente(const Clausula& Ci, const Clausula& Cj,
                                          const Literal& litI, const Literal& litJ,
                                          const map<string, string>& sust) {
    vector<Literal> nuevosLits; // Almacena los literales para la nueva cláusula
    for (int i = 0; i < Ci.obtenerTamanio(); i++) { //Recorre todos los literales
        Literal l = Ci.obtenerLiteral(i); // Asigna el literal de la pos actual a una variable auxiliar
        if (!l.esIgualA(litI)) { // Verifica que no sea el literal de la unificación
            nuevosLits.push_back(l.aplicarSustitucion(sust)); // Se aplica la sustitución para el resto de literales garantizando consistencia
        }
    }
    for (int j = 0; j < Cj.obtenerTamanio(); j++) { //Recorre todos los literales
        Literal l = Cj.obtenerLiteral(j); //Asigna el literal de la pos actual a una variable auxiliar
        if (!l.esIgualA(litJ)) { // Verifica que no sea el literal de la unificación
            nuevosLits.push_back(l.aplicarSustitucion(sust)); // Se aplica la sustitución para el resto de literales garantizando consistencia
        }
    }
    string origen = "Resolvente de C" + to_string(Ci.obtenerId()) + " y C" + to_string(Cj.obtenerId()); // Genera la descripción de origen de la nueva cláusula con la ID de las cláusulas que se operaron
    return Clausula(0, origen, nuevosLits); // Crea una nueva cláusula con su origen y literales respectivos para retornarla
}

// Resuelve por refutación hasta encontrar una contradicción o agotar sus opciones
bool MotorResolucion::ejecutar() {
    cout << "Iniciando motor de resolucion" << endl; // Impresión de encabezado
    bool nuevaClausulaEncontrada = true; // Verifica si se encuentran nuevas cláusulas, iniciado en true para entrar al while

    // Genera resolventes conforme encuentra más cláusulas que lo posibiliten 
    while (nuevaClausulaEncontrada) {
        nuevaClausulaEncontrada = false; // Reinicia el estado de la búsqueda cada iteración
        
        // Vectores auxiliares para almacenar los resolventes y los candidatos
        vector<Clausula> candidatosRonda; // "Hijos" derivados de las dos cláusulas padre  
        vector<pair<int, int>> padresCandidatos; // Índices de las dos cláusulas que generaron el candidato
        vector<pair<int, int>> litsCandidatos; // Índices de los literales cancelados en la unificación
        vector<map<string, string>> sustsCandidatos; // Sustituciones aplicadas en la unificación de literales

        // Doble for para comparar todas las posibles combinaciones de cláusulas
        for (int i = 0; i < (int)clausulas.size(); i++) {
            for (int j = 0; j < (int)clausulas.size(); j++) {
                // No resolver clásula con ella misma
                if (i == j) continue; 

                // No considera resoluciones en el soporte
                if (!estaEnSoportePorId(clausulas[i].obtenerId()) &&
                    !estaEnSoportePorId(clausulas[j].obtenerId())) continue;

                //Itera sobre todos los literales de ambas cláusulas con doble bucle
                for (int li = 0; li < clausulas[i].obtenerTamanio(); li++) {
                    for (int lj = 0; lj < clausulas[j].obtenerTamanio(); lj++) {
                        // Almacena el literal actual en variables auxiliares
                        Literal litI = clausulas[i].obtenerLiteral(li);
                        Literal litJ = clausulas[j].obtenerLiteral(lj);

                        if (litI.esComplementoDe(litJ)) { // Solo puede haber unificación si se pueden cancelar literales para derivar resolvente
                            map<string, string> sust = unificador.unificar(litI, litJ); // Llama al unificador para intentar hacer consistentes las variables
                            if (unificador.huboExito()) { // Solo si la unificación fue exitosa
                                Clausula res = generarResolvente(clausulas[i], clausulas[j], litI, litJ, sust); // Crea la nueva cláusula resolvente de la unificación
                                if (!yaExiste(res)) { // Si no exístía (duplicado), el resolvente (hijo) es un candidato
                                    candidatosRonda.push_back(res); // Guarda el candidato
                                    padresCandidatos.push_back({i, j}); // Almacena los índices de las cláusulas padres
                                    litsCandidatos.push_back({li, lj}); // Recopila los literales cancelados
                                    sustsCandidatos.push_back(sust); // Guarda la información de la unificación aplicada
                                }
                            }
                        }
                    }
                }
            }
        }

        // Si hay candidatos/hijos, aplicar best-first para elegir el mejor
        if (!candidatosRonda.empty()) {
            int mejorIdx = 0; // Índice del mejor candidato (menor tamaño)
            for (int k = 1; k < (int)candidatosRonda.size(); k++) { // Revisa todos los candidatos
                // Encuentra un candidato de menor tamaño (más simple/mejor) y guarda su índice
                if (candidatosRonda[k].obtenerTamanio() < candidatosRonda[mejorIdx].obtenerTamanio()) {
                    mejorIdx = k; // Almacena la posición del mejor candidato actual
                }
            }

            Clausula mejorResolvente = candidatosRonda[mejorIdx]; // Crea la clásula del mejor candidato
            int idxI = padresCandidatos[mejorIdx].first; // Almacena el índice la primera cláusula padre
            int idxJ = padresCandidatos[mejorIdx].second; // Almacena el índice de la segunda cláusula padre
            int lI = litsCandidatos[mejorIdx].first; // Almacena el índice del literal de la primera claúsula padre
            int lJ = litsCandidatos[mejorIdx].second; // Almacena el índice del literal de la segunda claúsula padre

            // Llama a la función imprimir paso con los resultados calculados del hijo óptimo según la heurística
            // Imprime en pantalla la información del movimiento hacia ese hijo/candidato
            imprimirPaso(clausulas[idxI], clausulas[idxJ],
                         clausulas[idxI].obtenerLiteral(lI),
                         clausulas[idxJ].obtenerLiteral(lJ),
                         sustsCandidatos[mejorIdx], mejorResolvente);

            agregarClausula(mejorResolvente); // Agrega el hijo/candidato a la base de conocimiento
            contadorPasos++; // Actualiza el número de pasos
            nuevaClausulaEncontrada = true; // Encontró una nueva clásula y continúa con el bucle while

            if (mejorResolvente.estaVacia()) return true; // Si el mejor hijo está vacío se encontró una contradicción, la consulta es verdadera
        }
    }
    return false; // Se recorrieron todas las combinaciones y no se halló contradicción
}

// Imprime la traza de las acciones en cada paso de la resolución
void MotorResolucion::imprimirPaso(const Clausula& ci, const Clausula& cj,
                                 const Literal& litI, const Literal& litJ,
                                 const map<string, string>& sust,
                                 const Clausula& resolvente) {
    // Imprime el enbezado
    cout << "-----------------------------------------------" << endl;
    cout << "=== PASO " << contadorPasos << " ===" << endl; // Imprime los pasos totales
    cout << "-----------------------------------------------" << endl;
    // Invoca los métodos de impresión para cláusulas y literales, agrega saltos de línea
    cout << "Clausula A: "; ci.imprimir();
    cout << "Clausula B: "; cj.imprimir();
    cout << "Literal cancelado de A: "; litI.imprimir(); cout << endl;
    cout << "Literal cancelado de B: "; litJ.imprimir(); cout << endl;
    unificador.imprimirSustituciones(sust); // Llama al método de impresión de las sustituciones realizadas
    cout << "Resolvente generada: "; resolvente.imprimir();
    if (resolvente.estaVacia()) { // Se llegó a una contradicción
        cout << "  *** ¡CLAUSULA VACIA ENCONTRADA! ***" << endl;
    }
    cout << endl;
}