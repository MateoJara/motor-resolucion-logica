# Motor de Resolución por Refutación

Motor de inferencia en lógica de primer orden que implementa el algoritmo de **resolución por refutación** (Robinson), incluyendo unificación de variables.

## ¿Cómo funciona?

1. Se ingresa una **base de conocimiento**: un conjunto de cláusulas (disyunciones de literales), donde cada literal es un predicado con argumentos, posiblemente negado.
2. Se ingresa la **negación de la consulta** que se quiere demostrar, como una cláusula adicional.
3. El motor busca pares de literales complementarios en distintas cláusulas que puedan **unificarse** (encontrar una sustitución de variables que los haga coincidir) y genera cláusulas **resolventes**.
4. El proceso se repite hasta:
   - Derivar la **cláusula vacía** → la negación de la consulta lleva a una contradicción, por lo tanto la consulta original es **verdadera**.
   - **Saturar** la base de conocimiento sin encontrar contradicción → la consulta **no pudo ser demostrada**.

## Estructura

| Archivo | Descripción |
|---|---|
| [Literal.h](Literal.h) / [Literal.cpp](Literal.cpp) | Representa un predicado con argumentos y su estado de negación. |
| [Clausula.h](Clausula.h) / [Clausula.cpp](Clausula.cpp) | Representa una disyunción de literales (una cláusula). |
| [Unificador.h](Unificador.h) / [Unificador.cpp](Unificador.cpp) | Intenta unificar dos literales, generando el mapa de sustituciones necesario. |
| [MotorResolucion.h](MotorResolucion.h) / [MotorResolucion.cpp](MotorResolucion.cpp) | Orquesta el algoritmo de resolución: gestiona la base de cláusulas, genera resolventes y ejecuta el ciclo de refutación. |
| [main.cpp](main.cpp) | Interfaz de consola para ingresar la base de conocimiento y la consulta, y correr el motor. |

## Compilación y ejecución

```bash
g++ -std=c++17 -o motor main.cpp Literal.cpp Clausula.cpp Unificador.cpp MotorResolucion.cpp
./motor
```

El programa solicita interactivamente el número de cláusulas de la base de conocimiento, sus literales (predicado, negación, argumentos), y luego la cláusula que representa la negación de la consulta a demostrar.
