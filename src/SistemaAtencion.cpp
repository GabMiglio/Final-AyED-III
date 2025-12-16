#include "../include/SistemaAtencion.h"
#include <iostream>

// 1. CREAR FICHA DE ATENCION
// Crea una nueva ficha y la agrega a la cola de espera
void SistemaAtencion::crearFicha() {
    cout << "\n=== CREAR NUEVA FICHA DE ATENCION ===" << endl;
    
    // Solicitar datos del cliente
    string nombre, telefono, email;
    cout << "Ingrese nombre del cliente: ";
    cin.ignore();
    getline(cin, nombre);
    cout << "Ingrese telefono: ";
    getline(cin, telefono);
    cout << "Ingrese email: ";
    getline(cin, email);
    Cliente cliente(nombre, telefono, email);
    
    // Solicitar datos del vehículo
    string patente, marca, modelo;
    int anio;
    cout << "\nIngrese patente del vehiculo: ";
    getline(cin, patente);
    cout << "Ingrese marca: ";
    getline(cin, marca);
    cout << "Ingrese modelo: ";
    getline(cin, modelo);
    cout << "Ingrese anio: ";
    cin >> anio;
    Vehiculo vehiculo(patente, marca, modelo, anio);
    
    // Solicitar datos del servicio
    string tipoServicio, descripcion;
    double precio;
    cout << "\nIngrese tipo de servicio: ";
    cin.ignore();
    getline(cin, tipoServicio);
    cout << "Ingrese descripcion: ";
    getline(cin, descripcion);
    cout << "Ingrese precio: $";
    cin >> precio;
    Service servicio(tipoServicio, descripcion, precio);
    
    // Crear la ficha y agregarla a la cola
    FichaAtencion ficha(cliente, vehiculo, servicio);
    colaEspera.push(ficha);
    
    cout << "\n¡Ficha #" << ficha.getNumeroFicha() << " creada y agregada a la cola!" << endl;
}

// 2. ATENDER SERVICIO (por orden de llegada)
// Saca la primera ficha de la cola y la procesa
void SistemaAtencion::atenderServicio() {
    if (colaEspera.empty()) {
        cout << "\nNo hay fichas en espera para atender." << endl;
        return;
    }
    
    // Obtener la primera ficha de la cola (FIFO)
    FichaAtencion ficha = colaEspera.front();
    colaEspera.pop();  // Eliminar de la cola
    
    cout << "\n=== ATENDIENDO SERVICIO ===" << endl;
    ficha.mostrar();
    
    // Marcar el servicio como completado
    ficha.getServicio().setCompletado(true);
    
    // Agregar a la lista de servicios realizados
    serviciosRealizados.push_back(ficha);
    
    cout << "¡Servicio completado y registrado!" << endl;
}

// 3. CARGAR FICHA DE ATENCION
// Permite modificar los datos de una ficha específica en la cola
void SistemaAtencion::cargarFicha() {
    if (colaEspera.empty()) {
        cout << "\nNo hay fichas en la cola para modificar." << endl;
        return;
    }
    
    int numeroFicha;
    cout << "\nIngrese el numero de ficha a modificar: ";
    cin >> numeroFicha;
    
    // Como queue no permite acceso aleatorio, necesitamos crear una cola temporal
    queue<FichaAtencion> colaTemp;
    bool encontrada = false;
    
    while (!colaEspera.empty()) {
        FichaAtencion ficha = colaEspera.front();
        colaEspera.pop();
        
        if (ficha.getNumeroFicha() == numeroFicha && !encontrada) {
            encontrada = true;
            cout << "\nFicha encontrada. Ingrese nuevos datos:" << endl;
            
            // Modificar servicio (ejemplo: cambiar descripción y precio)
            string nuevaDesc;
            double nuevoPrecio;
            cout << "Nueva descripcion del servicio: ";
            cin.ignore();
            getline(cin, nuevaDesc);
            cout << "Nuevo precio: $";
            cin >> nuevoPrecio;
            
            ficha.getServicio().setDescripcion(nuevaDesc);
            ficha.getServicio().setPrecio(nuevoPrecio);
            
            cout << "\n¡Ficha actualizada!" << endl;
        }
        
        colaTemp.push(ficha);
    }
    
    // Restaurar la cola
    colaEspera = colaTemp;
    
    if (!encontrada) {
        cout << "Ficha no encontrada en la cola de espera." << endl;
    }
}

// 4. MOSTRAR FICHA DE ATENCION
// Busca y muestra una ficha específica (en cola o en realizados)
void SistemaAtencion::mostrarFicha() {
    int numeroFicha;
    cout << "\nIngrese el numero de ficha a mostrar: ";
    cin >> numeroFicha;
    
    // Buscar en la cola de espera
    queue<FichaAtencion> colaTemp = colaEspera;
    bool encontrada = false;
    
    while (!colaTemp.empty()) {
        FichaAtencion ficha = colaTemp.front();
        colaTemp.pop();
        
        if (ficha.getNumeroFicha() == numeroFicha) {
            cout << "\n=== FICHA EN COLA DE ESPERA ===" << endl;
            ficha.mostrar();
            encontrada = true;
            break;
        }
    }
    
    // Si no se encuentra, buscar en servicios realizados
    if (!encontrada) {
        for (const auto& ficha : serviciosRealizados) {
            if (ficha.getNumeroFicha() == numeroFicha) {
                cout << "\n=== FICHA EN SERVICIOS REALIZADOS ===" << endl;
                ficha.mostrar();
                encontrada = true;
                break;
            }
        }
    }
    
    if (!encontrada) {
        cout << "Ficha no encontrada." << endl;
    }
}

// 5. MOSTRAR LISTADO DE SERVICIOS (en consola/pantalla)
// Muestra todos los servicios que han sido completados
void SistemaAtencion::mostrarListadoServicios() {
    if (serviciosRealizados.empty()) {
        cout << "\nNo hay servicios realizados aun." << endl;
        return;
    }
    
    cout << "\n========================================" << endl;
    cout << "LISTADO DE SERVICIOS REALIZADOS" << endl;
    cout << "========================================" << endl;
    
    for (const auto& ficha : serviciosRealizados) {
        ficha.mostrar();
    }
    
    cout << "Total de servicios realizados: " << serviciosRealizados.size() << endl;
}

// Función auxiliar: Mostrar fichas en cola de espera
void SistemaAtencion::mostrarColaEspera() {
    if (colaEspera.empty()) {
        cout << "\nNo hay fichas en la cola de espera." << endl;
        return;
    }
    
    cout << "\n========================================" << endl;
    cout << "FICHAS EN COLA DE ESPERA" << endl;
    cout << "========================================" << endl;
    
    queue<FichaAtencion> colaTemp = colaEspera;
    int posicion = 1;
    
    while (!colaTemp.empty()) {
        FichaAtencion ficha = colaTemp.front();
        colaTemp.pop();
        cout << "Posicion " << posicion++ << ": Ficha #" << ficha.getNumeroFicha() 
             << " - Cliente: " << ficha.getCliente().getNombre() << endl;
    }
    
    cout << "Total en espera: " << colaEspera.size() << endl;
}
