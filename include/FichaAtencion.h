#ifndef FICHAATENCION_H
#define FICHAATENCION_H

#include "Cliente.h"
#include "Vehiculo.h"
#include "Service.h"

// Representa una ficha completa que contiene cliente, vehículo y servicio
class FichaAtencion {
private:
    static int contadorFichas;  // Contador estático para generar números de ficha únicos
    int numeroFicha;
    Cliente cliente;
    Vehiculo vehiculo;
    Service servicio;

public:
    // Constructor
    FichaAtencion(Cliente cli, Vehiculo veh, Service serv);
    
    // Getters
    int getNumeroFicha() const;
    Cliente& getCliente();
    Vehiculo& getVehiculo();
    Service& getServicio();
    
    // Mostrar ficha completa
    void mostrar() const;
};

#endif
