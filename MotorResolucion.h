// Define MotorResolucion.h si no ha sido definida previamente
#ifndef MOTORRESOLUCION_H
#define MOTORRESOLUCION_H

// Incluye la definición de la clase Clausula desde otro archivo
#include "Clausula.h"

// Incluye la definición de la clase Unificador desde otro archivo
#include "Unificador.h"

// Importa librerías estándar de C++ (std) para manejo de strings, contenedores y entrada/salida
#include <vector>
#include <string>
#include <map>
#include <iostream>

class MotorResolucion { // Declaracion de la clase MotorResolucion
private:
    // Declaración de atributos principales de la clase
    std::vector<Clausula> clausulas; // Vector que contiene todas las cláusulas del problema
    int contadorIdClausulas; // Almacena el número de identificación a asignar a la cláusula
    int contadorPasos; // Número entero que cuenta los pasos para hallar una solución
    Unificador unificador; // Instancia de unificador 
    std::vector<int> indicesSoporte; // Almacena los ID de las clásulas usadas en cada paso de la resolución

    // Métodos Privados
    void ordenarPorTamanio(std::vector<Clausula>& vec) const; // Ordena las cláusulas de menor a mayor tamaño para heurística de resolución
    bool yaExiste(const Clausula& nueva) const; // Verifica si la cláusula ya está en la base de conocimiento para evitar duplicados

    // Genera una nueva clásula resultante de dos cláusulas con literales unificables
    Clausula generarResolvente(const Clausula& Ci, const Clausula& Cj,
                               const Literal& litI, const Literal& litJ,
                               const std::map<std::string, std::string>& sust);

    // Imprime la traza de las acciones en cada paso de la resolución
    void imprimirPaso(const Clausula& ci, const Clausula& cj,
                      const Literal& litI, const Literal& litJ,
                      const std::map<std::string, std::string>& sust,
                      const Clausula& resolvente);

public:
    // Declaración de los métodos públicos de la clase
    MotorResolucion(); // Constructor por defecto

    void agregarClausula(Clausula c); // Agrega una cláusula la base de hechos
    void imprimirBaseConocimiento() const; // Imprime los contenidos de clausulas
    bool ejecutar(); // Resuelve por refutación hasta encontrar una contradicción o agotar sus opciones
    bool estaEnSoportePorId(int id) const; // Consulta si una cláusula identificada por ID está en el soporte usado para resolución
};

#endif // Termina la protección contra múltiples inclusiones