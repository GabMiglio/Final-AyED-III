#ifndef CLIENTE_H
#define CLIENTE_H

#include <string>
using namespace std;

// Almacena los datos personales del cliente
class Cliente {
private:
    string nombre;
    string telefono;
    string email;

public:
    // Constructor
    Cliente(string nom = "", string tel = "", string em = "");
    
    // Getters
    string getNombre() const;
    string getTelefono() const;
    string getEmail() const;
    
    // Setters
    void setNombre(string nom);
    void setTelefono(string tel);
    void setEmail(string em);
    
    // Mostrar información del cliente
    void mostrar() const;
};

#endif
