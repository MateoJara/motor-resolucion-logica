// Incluye la definición de la clase Unificador
#include "Unificador.h"

// Importa los métodos de la librería cctype desde la STL 
#include <cctype>

// Permite usar elementos de la std sin escribir std::
using namespace std;

// Constructor: Asume inicialmente el fracaso de la unificación 
Unificador::Unificador() {
    exito = false;
}

// Método Getter, retorna verdadero si la última unificación fue exitosa 
bool Unificador::huboExito() const {
    return exito;
}

// Determina si el string termino es una variable
bool Unificador::esVariable(const string& termino) const {
    if (termino.empty()) return false; // Un string vacío no puede ser una variable
    return islower(termino[0]); // Si es minúscula, entonces se considera variable
}

// Intenta unificar y devuelve un mapa con las sustituciones necesarias para lograr la unificación
map<string, string> Unificador::unificar(const Literal& a, const Literal& b) {
    exito = false; // La unificación no es exitosa si todavía no se ha completado
    map<string, string> sust; //Declara un mapa para almacenar las sustituciones

    // Obtiene los argumentos de cada literal y los almacena en un vector
    vector<string> argsA = a.obtenerArgumentos(); 
    vector<string> argsB = b.obtenerArgumentos();

    // Literales con distinto número de argumentos no pueden unificarse
    if (argsA.size() != argsB.size()) {
        return sust; // Retorna el mapa vacío
    }

    // Itera cada argumento dado que ya se comprobó que ambos literales tienen la misma cantidad de args
    for (int i = 0; i < (int)argsA.size(); i++) {
        // Almacena el argumento de la posición actual en una variable auxiliar
        string termA = argsA[i]; 
        string termB = argsB[i];

        map<string, string>::iterator itA = sust.find(termA); // Posiciona el iterador en la posición del término a si lo encuentra
        if (itA != sust.end()) termA = itA->second; // Si lo encontró, se asigna el valor del mapa a termA

        map<string, string>::iterator itB = sust.find(termB); // Posiciona el iterador en la posición del término b si lo encuentra
        if (itB != sust.end()) termB = itB->second; // Si lo encontró, se asigna el valor del mapa a termB

        // Si ya son iguales, no es necesario unificar
        if (termA == termB) {
            continue; // Pasa a la siguiente iteración del for 
        }

        
        if (esVariable(termA)) { // Verifica que termA sea una variable
            sust[termA] = termB; // Establece el valor como termB para la clave termA 
            for (map<string, string>::iterator it = sust.begin(); it != sust.end(); ++it) { // Recorre el mapa mediante iteradores
                if (it->second == termA) it->second = termB; // Actualiza las sustituciones que apuntaban a termA, para que apunten a termB
            }
        } else if (esVariable(termB)) { // Verifica que termB sea una variable
            sust[termB] = termA; // Establece el valor como termA para la clave termB 
            for (map<string, string>::iterator it = sust.begin(); it != sust.end(); ++it) { // Recorre el mapa mediante iteradores
                if (it->second == termB) it->second = termA; // Actualiza las sustituciones que apuntaban a termB, para que apunten a termA
            }
        } else { // Si ninguna es variable falla la unificación
            sust.clear(); // Se eliminan los contenidos del mapa
            return sust; // Se retorna el mapa vacío
        }
    }

    exito = true; // Si no salió de la función previamente, entonces no fracasó
    return sust; // Retorna el mapa para la unificación exitosa
}

// Imprime la traza de sustituciones 
void Unificador::imprimirSustituciones(const map<string, string>& sust) const {
    cout << "  Sustituciones: ";
    if (sust.empty()) { 
        cout << "(ninguna - terminos ya identicos)" << endl; // Imprime si falló/no hubo unificación
        return; // Termina la función
    }
    cout << "{ ";
    // Declara iteradores para el mapa sust
    map<string, string>::const_iterator it; 
    map<string, string>::const_iterator ultimo;
    ultimo = sust.end(); // El iterador ultimo siempre apunta al final de sust
    --ultimo; // Corrige para apuntar al último elemento de sust
    for (it = sust.begin(); it != sust.end(); ++it) { // Recorre el mapa de principio a fin
        cout << it->first << "->" << it->second; // Imprime clave, luego valor con formato
        if (it != ultimo) {
            cout << ", "; // Agrega comas para separar, expcept si es el último elemento
        }
    }
    cout << " }" << endl;
}