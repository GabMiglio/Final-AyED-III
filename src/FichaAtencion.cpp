#include "../include/FichaAtencion.h"
#include <iostream>

// Inicializar el contador estático
int FichaAtencion::contadorFichas = 0;

// Constructor
FichaAtencion::FichaAtencion(Cliente cli, Vehiculo veh, Service serv)
    : cliente(cli), vehiculo(veh), servicio(serv) {
    numeroFicha = ++contadorFichas;  // Asignar número de ficha único
}

// Getters
int FichaAtencion::getNumeroFicha() const { return numeroFicha; }
Cliente& FichaAtencion::getCliente() { return cliente; }
Vehiculo& FichaAtencion::getVehiculo() { return vehiculo; }
Service& FichaAtencion::getServicio() { return servicio; }

// Mostrar ficha completa
void FichaAtencion::mostrar() const {
    cout << "\n========================================" << endl;
    cout << "FICHA DE ATENCION #" << numeroFicha << endl;
    cout << "========================================" << endl;
    cliente.mostrar();
    cout << "---" << endl;
    vehiculo.mostrar();
    cout << "---" << endl;
    servicio.mostrar();
    cout << "========================================\n" << endl;
}
