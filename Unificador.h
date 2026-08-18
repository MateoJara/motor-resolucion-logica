// Define Unificador.h si no ha sido definida previamente
#ifndef UNIFICADOR_H
#define UNIFICADOR_H

// Incluye la definición de la clase Literal desde otro archivo
#include "Literal.h"

// Importa librerías estándar de C++ (std) para manejo de strings, contenedores y entrada/salida
#include <map>
#include <string>
#include <vector>
#include <iostream>

class Unificador { // Declaracion de la clase Unificador
private:
    // Declaración de atributos principales de la clase
    bool exito; // Verifica que la unificación de variables se haya llevado a cabo
    bool esVariable(const std::string& termino) const; // Determina si un término es una variable durante la unificación

public:
    // Declaración de los principales métodos de la clase
    Unificador(); // Constructor vacío/por defecto de una instancia de unificador

    bool huboExito() const; // Método getter del éxito de la unificación

    // Método principal: intenta unificar dos literales
    // Devuelve un mapa con las sustituciones necesarias para lograr la unificación
    std::map<std::string, std::string> unificar(const Literal& a,
                                                const Literal& b);

    // Imprime en consola la traza de sustituciones generadas por la unificación
    void imprimirSustituciones(const std::map<std::string, std::string>& sust) const;
};

#endif // Termina la protección contra múltiples inclusiones