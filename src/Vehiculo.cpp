#include "../include/Vehiculo.h"
#include <iostream>

// Constructor
Vehiculo::Vehiculo(string pat, string mar, string mod, int an)
    : patente(pat), marca(mar), modelo(mod), anio(an) {}

// Getters
string Vehiculo::getPatente() const { return patente; }
string Vehiculo::getMarca() const { return marca; }
string Vehiculo::getModelo() const { return modelo; }
int Vehiculo::getAnio() const { return anio; }

// Setters
void Vehiculo::setPatente(string pat) { patente = pat; }
void Vehiculo::setMarca(string mar) { marca = mar; }
void Vehiculo::setModelo(string mod) { modelo = mod; }
void Vehiculo::setAnio(int an) { anio = an; }

// Mostrar información del vehículo
void Vehiculo::mostrar() const {
    cout << "Vehiculo: " << marca << " " << modelo << " (" << anio << ")" << endl;
    cout << "Patente: " << patente << endl;
}
