// Define Literal.h si no ha sido definida previamente
#ifndef LITERAL_H
#define LITERAL_H

// Importa librerías estándar de C++ (std) para manejo de strings, contenedores y entrada/salida
#include <string>
#include <vector>
#include <map>
#include <iostream>

class Literal { // Declaración de la clase Literal
private:
    // Declaración de atributos principales de la clase
    std::string predicado; // Almacena el tipo de predicado del literal
    std::vector<std::string> argumentos; // Contenedor dinámico de los argumentos que componen el literal
    bool negado; // Es verdadero si el literal es una negación, falso de lo contrario

public:
    // Declaración de los métodos principales de la clase
    Literal(); // Constructor vacío de un literal
    Literal(std::string p, std::vector<std::string> args, bool n); // Constructor con parámetros de un literal

    // Métodos getter para predicado y argumentos
    std::string obtenerPredicado() const;
    std::vector<std::string> obtenerArgumentos() const;

    bool estaNegado() const; // Indica si el literal está o no negado
    void invertirNegacion(); // Invierte el estado de un literal negado
    std::string aTexto() const; // Convierte el literal en un string para impresión en pantalla
    void imprimir() const; // Imprime el string del literal en consola

    bool esIgualA(const Literal& otro) const; // Verifica si el literal es igual a otro literal
    bool esComplementoDe(const Literal& otro) const; // Verifica si el otro literal es la negación del literal actual

    // Aplica una sustitución de variables según un mapa clave-valor
    Literal aplicarSustitucion(const std::map<std::string, std::string>& sustituciones) const;
};

#endif // Termina la protección contra múltiples inclusiones