// Incluye la definición de la clase literal
#include "Literal.h"

// Permite usar elementos de la std sin escribir std::
using namespace std;

// Constructor vacío de un literal: Asume inicialmente que no es una negación
Literal::Literal() {
    predicado = "";
    negado = false;
}

// Constructor de un literal basado en parámetros
Literal::Literal(string p, vector<string> args, bool n) {
    predicado = p; // Asigna el valor p al atributo predicado
    argumentos = args; // Asigna el valor args al atributo argumentos
    negado = n; // Asigna el valor n al atributo negado
}

// Método getter de predicado, retorna un string
string Literal::obtenerPredicado() const {
    return predicado;
}

// Método getter de argumentos, retorna un vector
vector<string> Literal::obtenerArgumentos() const {
    return argumentos;
}

// Método Getter, devuelve si el literal está negado
bool Literal::estaNegado() const {
    return negado;
}

// Invierte el estado de negación (true -> false, false -> true)
void Literal::invertirNegacion() {
    negado = !negado;
}

// Convierte el literal a un string para impresión en pantalla
string Literal::aTexto() const {
    string resultado = ""; // Inicializa el string vacío
    if (negado) {
        resultado += "NOT_"; // Concatena NOT_ a los predicados negados para indicarle al usuario
    }
    resultado += predicado + "("; // Agrega un paréntesis para incluir los argumentos adentro
    for (int i = 0; i < (int)argumentos.size(); i++) { // Itera sobre todos los argumentos del predicado
        resultado += argumentos[i]; // Concatena el argumento de la posición actual al string del literal
        if (i < (int)argumentos.size() - 1) {
            resultado += ","; // Agrega una coma al string, excepto si es el último argumento
        }
    }
    resultado += ")"; // Cierra el paréntesis donde se incluyen los argumentos
    return resultado; // Retorna el literal con su respectiva negación, predicado y argumentos en formato
}

// Imprime el pantalla el string generado por aTexto()
void Literal::imprimir() const {
    cout << aTexto();
}

// Verifica si el literal actual es igual al literal otro
bool Literal::esIgualA(const Literal& otro) const {
    if (predicado != otro.predicado) return false; // Si el predicado es distinto, no es el mismo literal
    if (negado != otro.negado) return false; // Si el estado de negación es distinto, no es el mismo literal
    if (argumentos.size() != otro.argumentos.size()) return false; // Si no tiene el mismo número de args, no puede ser el mismo literal
    for (int i = 0; i < (int)argumentos.size(); i++) { // Traversa los argumentos
        if (argumentos[i] != otro.argumentos[i]) return false; // Si los argumentos en la posición actual son distintos, son distintos literales
    }
    return true; // Si no encontró ningún argumento, predicado o negación distinta, entonces son iguales
}

// Verifica si otro es la negación de este literal
bool Literal::esComplementoDe(const Literal& otro) const {
    if (predicado != otro.predicado) return false; // Si el predicado es distinto, no es complemento
    if (negado == otro.negado) return false; // Los complementos deben tener un estado de negación opuesto
    if (argumentos.size() != otro.argumentos.size()) return false; // Si no tienen el mismo # de args, no es complemento
    return true; // Si cumple con todas las condiciones anteriores, es complemento
}

// Reemplaza un argumento viejo por uno nuevo
Literal Literal::aplicarSustitucion(const map<string, string>& sustituciones) const { // Recibe un mapa cuya clave es el arg actual, y valor es el nuevo arg
    vector<string> argumentosNuevos; // Almacena todos los argumentos nuevos en el contenedor
    for (int i = 0; i < (int)argumentos.size(); i++) { // Itera sobre los argumentos del literal 
        string argActual = argumentos[i]; // Almacena temporalmente el argumento actual en una variable auxiliar
        map<string, string>::const_iterator encontrado; // Crea un iterador para recorrer el mapa sustituciones
        encontrado = sustituciones.find(argActual); // Devuelve el iterador en la posición si encuentra el argumento actual, si no apunta al final
        if (encontrado != sustituciones.end()) { // Verifica que si haya encontrado el argumento actual
            argumentosNuevos.push_back(encontrado->second); // Agrega el nuevo argumento al vector
        } else {
            argumentosNuevos.push_back(argActual); // Agrega el argumento actual al vector, si no hay nuevo
        }
    }
    return Literal(predicado, argumentosNuevos, negado); // Crea un literal con los argumentos nuevos
}