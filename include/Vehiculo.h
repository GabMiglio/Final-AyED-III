#ifndef VEHICULO_H
#define VEHICULO_H

#include <string>
using namespace std;

// Almacena los datos del vehículo del cliente
class Vehiculo {
private:
    string patente;
    string marca;
    string modelo;
    int anio;

public:
    // Constructor
    Vehiculo(string pat = "", string mar = "", string mod = "", int an = 0);
    
    // Getters
    string getPatente() const;
    string getMarca() const;
    string getModelo() const;
    int getAnio() const;
    
    // Setters
    void setPatente(string pat);
    void setMarca(string mar);
    void setModelo(string mod);
    void setAnio(int an);
    
    // Mostrar información del vehículo
    void mostrar() const;
};

#endif
