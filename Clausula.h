// Define Clausula.h si no ha sido definida previamente
#ifndef CLAUSULA_H
#define CLAUSULA_H

// Incluye la definición de la clase Literal desde otro archivo
#include "Literal.h"

// Importa librerías estándar de C++ (std) para manejo de strings, contenedores y entrada/salida
#include <string>
#include <vector>
#include <map>
#include <iostream>

class Clausula { // Declaracion de la clase Clausula
private:
    // Declaración de atributos principales de la clase
    int identificador; // Número de la clausula ingresada
    std::string descripcionOrigen; // Describe el origen de la clausula
    std::vector<Literal> literales; // Vector que almacena dinámicamente los literales de la clasula

public:
    // Declaración de los principales métodos de la clase
    Clausula(); // Constructor vacío/por defecto para un objeto de tipo clausula
    Clausula(int id, std::string origen, std::vector<Literal> lits); /* Constructor que inicializa una 
                                                                     clausula con los parámetors recibidos */
    //Métodos getter y setter para ID y Origen                                                                
    int obtenerId() const; 
    void asignarId(int id); 
    std::string obtenerOrigen() const;
    void asignarOrigen(std::string origen);

    int obtenerTamanio() const; // Retorna el número de literales en el vector
    bool estaVacia() const; // Verifica si el vector de literales está vacío

    void agregarLiteral(const Literal& lit); // Agrega un literal al vector 
    Literal obtenerLiteral(int indice) const; // Retorna el literal ubicado en la posición índice del vector

    void imprimir() const; // Imprime la clausula en consola
    std::string aTexto() const; // Convierte los literales en un string que conforma la clausula

    bool esIgualA(const Clausula& otra) const; // Revisa si dos clausulas son iguales
};

#endif // Termina la protección contra múltiples inclusiones