#include "../include/Service.h"
#include <iostream>

// Constructor
Service::Service(string tipo, string desc, double prec)
    : tipoServicio(tipo), descripcion(desc), precio(prec), completado(false) {}

// Getters
string Service::getTipoServicio() const { return tipoServicio; }
string Service::getDescripcion() const { return descripcion; }
double Service::getPrecio() const { return precio; }
bool Service::isCompletado() const { return completado; }

// Setters
void Service::setTipoServicio(string tipo) { tipoServicio = tipo; }
void Service::setDescripcion(string desc) { descripcion = desc; }
void Service::setPrecio(double prec) { precio = prec; }
void Service::setCompletado(bool comp) { completado = comp; }

// Mostrar información del servicio
void Service::mostrar() const {
    cout << "Servicio: " << tipoServicio << endl;
    cout << "Descripcion: " << descripcion << endl;
    cout << "Precio: $" << precio << endl;
    cout << "Estado: " << (completado ? "COMPLETADO" : "PENDIENTE") << endl;
}
