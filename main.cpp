// Incluye la definición de la clase MotorResolucion desde otro archivo
#include "MotorResolucion.h"

// Importa librerías de la STL para manejo y control de inputs y outputs
#include <iostream>
#include <limits>

// Constructor vacío de una clausula con valores por defecto
using namespace std;

// Crea un literal a partir de los datos ingresados por consola 
Literal crearLiteralUsuario() {
    string predicado; // Almacena el predicado del literal
    int numArgs; // Almacena el número de argumentos del predicado
    char negadoChar; // Permite al usuario especificar si el literal es una negación
    bool negado; // Verifica si el literal es una negación 
    vector<string> args; // Almacena los argumentos del predicado

    // Solicita el nombre del predicado
    cout << "  - Nombre del predicado: ";
    cin >> predicado;

    // Consulta si el predicado es una negación o no 
    cout << "  - ¿Esta negado? (s/n): "; // Se entiendo S/s como si, y N/n como no
    cin >> negadoChar;
    negado = (negadoChar == 's' || negadoChar == 'S'); // Considera inputs en minúscula y mayúscula

    // Solicita al usuario el número de argumentos para el predicado
    cout << "  - Numero de argumentos: ";
    while (!(cin >> numArgs)) { // Valida la entrada numérica del usuario
        cout << "    Por favor ingresa un numero valido: ";
        cin.clear(); // Limpia el estado de error en el cin 
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignora todos los caracteres restantes en el buffer
    }

    // Solicita tantos argumentos como el usuario especificó
    for (int i = 0; i < numArgs; ++i) {
        string arg; // Crea un string vacío para almacenar el argumento ingresado por consola
        cout << "    Argumento " << (i + 1) << ": "; // Indica al usuario el número de argumento en el que va, corrige cero indexación
        cin >> arg;
        args.push_back(arg); // Agrega el argumento al final del vector de argumentos del nuevo literal 
    }

    return Literal(predicado, args, negado); // Crea un nuevo literal con la información recopilada en la función
}

// Crea una cláusula a partir de los datos ingresados por el usuario
Clausula crearClausulaUsuario(string origen) {
    int numLiterales; // Cuenta el número de literales que componen la cláusula
    vector<Literal> literales; // Contenedor que almacena los literales de la cláusula

    // Solicita al usuario el número de literales de la cláusula
    cout << "Numero de literales para esta clausula: ";
    while (!(cin >> numLiterales) || numLiterales < 1) { // Valida la entrada del usuario
        cout << "Por favor ingresa un numero valido (minimo 1): ";
        cin.clear(); // Limpia el cin 
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignora todos los caracteres restantes en el buffer
    }

    // Solicita al usuario tantos literales como este especificó
    for (int i = 0; i < numLiterales; ++i) {
        cout << " Literal " << (i + 1) << ":" << endl;
        literales.push_back(crearLiteralUsuario()); // Agrega los literales al vector de almacenamiento
    }

    return Clausula(0, origen, literales); // Retorna la cláusula generado por el input de usuario
}

// Flujo principal del programa
int main() {
    MotorResolucion motor; // Genera una instancia de MotorResolución para ejecutar el algoritmo de refutación
    int numClausulasBase; // Contador de número de cláusulas en la base de conocimiento

    // Impresión de encabezado
    cout << "============================================" << endl;
    cout << "       CONFIGURACION DEL MOTOR DE LOGICA    " << endl;
    cout << "============================================" << endl;
    cout << endl;

    // Solicita al usuario el número de cláusulas necesarias para ejecutar la consulta
    cout << "¿Cuantas clausulas desea agregar a la Base de Conocimiento? ";
    while (!(cin >> numClausulasBase) || numClausulasBase < 0) { // Valida la entrada
        cout << "Por favor ingresa un numero valido: ";
        cin.clear(); // Limpia cualquier error en el cin
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Despeja el buffer 
    }

    // Crea tantas cláusulas como especificó el usuario
    for (int i = 0; i < numClausulasBase; ++i) {
        cout << "\n--- Clausula de Base de Conocimiento " << (i + 1) << " ---" << endl;
        motor.agregarClausula(crearClausulaUsuario("Base de conocimiento")); 
    }

    // Solicita al usuario una claúsula adicional para actuar como la pregunta a responder mediante el algoritmo
    cout << "\n--- Negacion de la Consulta (Query) ---" << endl;
    cout << "Ingrese la clsusula que representa la negacion de lo que desea demostrar:" << endl;
    motor.agregarClausula(crearClausulaUsuario("Negacion de la consulta"));

    cout << endl;
    cout << "Iniciando motor de resolucion..." << endl;
    motor.imprimirBaseConocimiento(); // Imprime todas las claúsulas agregadas por el usuario en consola

    bool resultado = motor.ejecutar(); // Invoca el método de resolución por refutación mediante la instancia del motor

    // Impresión de encabezado
    cout << endl;
    cout << "============================================" << endl;
    cout << "           RESULTADO DE LA INFERENCIA       " << endl;
    cout << "============================================" << endl;

    // Imprime mensaje de éxito si la consulta es verdadera
    if (resultado) {
        cout << endl;
        cout << "  CONCLUSION: La consulta es VERDADERA." << endl;
        cout << endl;
        cout << "  Se demostro por refutacion logica." << endl;
        cout << "  La negacion de la consulta lleva a una" << endl;
        cout << "  contradiccion con la base de conocimiento." << endl;
    } else { // Imprime mensaje para comunicar que no se encontró una contradicción
        cout << endl;
        cout << "  CONCLUSION: La consulta NO pudo ser demostrada." << endl;
        cout << endl;
        cout << "  El motor no encontro la clausula vacia." << endl;
        cout << "  La base de conocimiento esta saturada." << endl;
    }

    // Impresión de formato
    cout << endl;
    cout << "============================================" << endl;
    cout << "           FIN DEL PROGRAMA                 " << endl;
    cout << "============================================" << endl;
    cout << endl;

    return 0;
}