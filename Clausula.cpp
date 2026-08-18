// Incluye la definición de la clase clausula
#include "Clausula.h" 

// Permite usar elementos de la std sin escribir std::
using namespace std; 

// Constructor vacío de una clausula con valores por defecto
Clausula::Clausula() { 
    identificador     = 0;
    descripcionOrigen = "";
}

// Constructor de una clausula con parámetors   
Clausula::Clausula(int id, string origen, vector<Literal> lits) {
    identificador     = id; // Asigna el valor id al atributo identificador
    descripcionOrigen = origen; // Asigna el valor origen al atributo descripcionOrigen
    literales         = lits; // Asigna el valor lits al atributo literales
}

// Método getter de ID, retorna el valor del atributo
int Clausula::obtenerId() const {
    return identificador;
}

// Método setter de ID, asigna el valor id al atributo identificador
void Clausula::asignarId(int id) {
    identificador = id;
}

// Método getter de origen, retorna el string con la descripción
string Clausula::obtenerOrigen() const {
    return descripcionOrigen;
}

// Método setter de origen, asigna el string origen al atributo descripcionOrigen
void Clausula::asignarOrigen(string origen) {
    descripcionOrigen = origen;
}

// Retorna el número de literales como un número entero
int Clausula::obtenerTamanio() const {
    return (int)literales.size(); // Casteo de size_t a int para retornar
}

// Verifica si el vector de literales está vacío
bool Clausula::estaVacia() const {
    return literales.empty();
}

// Agrega el literal lit a la última posición del vector de literales
void Clausula::agregarLiteral(const Literal& lit) {
    literales.push_back(lit);
}

// Retorna una copia del literal ubicado en la posición indice del vector 
Literal Clausula::obtenerLiteral(int indice) const {
    return literales[indice];
}

void Clausula::imprimir() const {
    cout << "C" << identificador << " (" << descripcionOrigen << "): "; //Imprime el número de la clausula en formato CX
    if (estaVacia()) { // Verifica si el vector está vacío
        cout << "{ }" << endl; // Si es el caso imprime una clausula vacía
    } else {
        for (int i = 0; i < (int)literales.size(); i++) { // Itera sobre todos los literales del vector
            literales[i].imprimir(); // Imprime el literal, con el método de esa clase
            if (i < (int)literales.size() - 1) { // Revisa que no este en el último literal del vector
                cout << " | "; // Imprime un | para separar el resto de literales
            }
        }
        cout << endl; // Salto de línea entre clausulas
    }
}

string Clausula::aTexto() const {
    if (estaVacia()) return "{ }"; // Caso de cláusula vacía
    string res = ""; // Crea un string vacío para retornar
    for (int i = 0; i < (int)literales.size(); i++) { // Itera sobre todos los literales
        res += literales[i].aTexto(); // Concatena el literal convertido a texto al string de la cláusula
        if (i < (int)literales.size() - 1) res += " | "; // Agrega el separador entre literales si no es el último
    }
    return res; // Retorna el string de la cláusula con todos los literales
}

bool Clausula::esIgualA(const Clausula& otra) const {
    if (literales.size() != otra.literales.size()) { 
        return false; // Si no contienen el mismo número de literales no es igual
    }
    for (int i = 0; i < obtenerTamanio(); i++) { 
        Literal litDeEsta = literales[i]; // Almacena el literal de la cadena original para la posición actual
        Literal litDeOtra = otra.literales[i]; // Almacena el literal de la otra cadena para la posición actual
        if (litDeEsta.esIgualA(litDeOtra) == false) { // Llama a esIgualA de la clase Literal
            return false; // Si al menos son distintos en un literal se retorna falso
        }
    }
    return true; // Si no se encontró ningún literal distinto entonces son iguales
}