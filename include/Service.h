#ifndef SERVICE_H
#define SERVICE_H

#include <string>
using namespace std;

// Almacena los datos del servicio a realizar
class Service {
private:
    string tipoServicio;  // Ej: "Cambio de aceite", "Alineación", etc.
    string descripcion;
    double precio;
    bool completado;

public:
    // Constructor
    Service(string tipo = "", string desc = "", double prec = 0.0);
    
    // Getters
    string getTipoServicio() const;
    string getDescripcion() const;
    double getPrecio() const;
    bool isCompletado() const;
    
    // Setters
    void setTipoServicio(string tipo);
    void setDescripcion(string desc);
    void setPrecio(double prec);
    void setCompletado(bool comp);
    
    // Mostrar información del servicio
    void mostrar() const;
};

#endif
