#include "pch.h"
#include <iostream>
#include <string>

using namespace System;
using namespace System::Collections::Generic;

// Clase Robot con los cuatro atributos requeridos
public ref class Robot {
private:
    int id;
    int nivelBateria;
    String^ modelo;
    double capacidadCarga;

public:
    // Constructor
    Robot(int id, int nivelBateria, String^ modelo, double capacidadCarga) {
        this->id = id;
        this->nivelBateria = nivelBateria;
        this->modelo = modelo;
        this->capacidadCarga = capacidadCarga;
    }

    // Propiedades
    int getId() { return id; }

    int getNivelBateria() { return nivelBateria; }
    void setNivelBateria(int value) { nivelBateria = value; }

    String^ getModelo() { return modelo; }

    double getCapacidadCarga() { return capacidadCarga; }
};

// Clase principal del sistema
public ref class SistemaRecargaRobots {
private:
    Queue<Robot^>^ colaRobots;
    int contadorId;

public:
    // Constructor
    SistemaRecargaRobots() {
        colaRobots = gcnew Queue<Robot^>();
        contadorId = 1;
    }

    // Método para registrar un robot
    void RegistrarRobot() {
        int nivelBateria;
        String^ modelo;
        double capacidadCarga;

        // Solicitar nivel de batería con validación
        do {
            Console::Write("Ingrese nivel de batería (0-100): ");
            String^ input = Console::ReadLine();
            if (Int32::TryParse(input, nivelBateria)) {
                if (nivelBateria >= 0 && nivelBateria <= 100) {
                    break;
                }
            }
            Console::WriteLine("Error: El nivel de batería debe estar entre 0 y 100.");
        } while (true);

        // Solicitar modelo
        Console::Write("Ingrese modelo del robot: ");
        modelo = Console::ReadLine();

        // Solicitar capacidad de carga con validación
        do {
            Console::Write("Ingrese capacidad de carga máxima (kg): ");
            String^ input = Console::ReadLine();
            if (Double::TryParse(input, capacidadCarga)) {
                if (capacidadCarga > 0) {
                    break;
                }
            }
            Console::WriteLine("Error: La capacidad de carga debe ser un número positivo.");
        } while (true);

        // Crear y agregar el robot a la cola
        Robot^ nuevoRobot = gcnew Robot(contadorId, nivelBateria, modelo, capacidadCarga);
        colaRobots->Enqueue(nuevoRobot);
        contadorId++;

        Console::WriteLine("Robot '{0}', ID: {1} registrado en la cola.", modelo, nuevoRobot->getId());
        MostrarEstadoCola();
    }

    // Método para atender un robot
    void AtenderRobot() {
        if (colaRobots->Count == 0) {
            Console::WriteLine("La cola está vacía. No hay robots para atender.");
            return;
        }

        // Obtener el primer robot de la cola
        Robot^ robotAtendido = colaRobots->Dequeue();

        Console::WriteLine("Atendiendo robot '{0}', ID: {1}... Batería: {2}%",
            robotAtendido->getModelo(), robotAtendido->getId(), robotAtendido->getNivelBateria());

        // Simular recarga al 100%
        robotAtendido->setNivelBateria(100);

        Console::WriteLine("Robot '{0}', ID: {1} recargado al 100%.",
            robotAtendido->getModelo(), robotAtendido->getId());
        MostrarEstadoCola();
    }

    // Método para finalizar la ejecución
    bool FinalizarEjecucion() {
        if (colaRobots->Count > 0) {
            Console::WriteLine("Advertencia: Aún hay {0} robot(es) pendiente(s).", colaRobots->Count);
            MostrarEstadoCola();

            Console::Write("¿Seguro que desea finalizar? (s/n): ");
            String^ respuesta = Console::ReadLine();

            if (respuesta->ToLower() == "s") {
                Console::WriteLine("Sistema detenido.");
                Console::WriteLine("Robots atendidos: {0}", contadorId - 1 - colaRobots->Count);
                Console::WriteLine("Robots pendientes: {0}", colaRobots->Count);
                MostrarEstadoCola();
                return true;
            }
            return false;
        }
        else {
            Console::WriteLine("Sistema detenido.");
            Console::WriteLine("Robots atendidos: {0}", contadorId - 1);
            Console::WriteLine("Robots pendientes: 0");
            return true;
        }
    }

    // Método para mostrar el estado actual de la cola
    void MostrarEstadoCola() {
        if (colaRobots->Count == 0) {
            Console::WriteLine("Estado actual: []");
            return;
        }

        // Crear un array temporal para recorrer la cola sin modificarla
        array<Robot^>^ arrayTemporal = colaRobots->ToArray();
        Console::Write("Estado actual: [");

        for (int i = 0; i < arrayTemporal->Length; i++) {
            Console::Write(arrayTemporal[i]->getModelo());
            if (i < arrayTemporal->Length - 1) {
                Console::Write(", ");
            }
        }

        Console::WriteLine("]");
    }

    // Método para ejecutar el sistema
    void Ejecutar() {
        int opcion;

        do {
            Console::WriteLine("=== Sistema de Control de Recarga de Robots ===");
            Console::WriteLine("1. Registrar un robot");
            Console::WriteLine("2. Atender un robot");
            Console::WriteLine("3. Finalizar ejecución");
            Console::Write("Seleccione una opción (1-3): ");

            String^ input = Console::ReadLine();
            if (Int32::TryParse(input, opcion)) {
                switch (opcion) {
                case 1:
                    RegistrarRobot();
                    break;
                case 2:
                    AtenderRobot();
                    break;
                case 3:
                    if (FinalizarEjecucion()) {
                        return;
                    }
                    break;
                default:
                    Console::WriteLine("Opción no válida. Por favor, seleccione 1, 2 o 3.");
                    break;
                }
            }
            else {
                Console::WriteLine("Entrada no válida. Por favor, ingrese un número.");
            }

            Console::WriteLine();
        } while (true);
    }
};

// Función principal
int main() {
    SistemaRecargaRobots^ sistema = gcnew SistemaRecargaRobots();
    sistema->Ejecutar();
    return 0;
}