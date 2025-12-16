#include "../include/Cliente.h"
#include <iostream>

// Constructor
Cliente::Cliente(string nom, string tel, string em) 
    : nombre(nom), telefono(tel), email(em) {}

// Getters
string Cliente::getNombre() const { return nombre; }
string Cliente::getTelefono() const { return telefono; }
string Cliente::getEmail() const { return email; }

// Setters
void Cliente::setNombre(string nom) { nombre = nom; }
void Cliente::setTelefono(string tel) { telefono = tel; }
void Cliente::setEmail(string em) { email = em; }

// Mostrar información del cliente
void Cliente::mostrar() const {
    cout << "Cliente: " << nombre << endl;
    cout << "Telefono: " << telefono << endl;
    cout << "Email: " << email << endl;
}
