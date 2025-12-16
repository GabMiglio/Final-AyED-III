#include <iostream>
#include <string>
#include <queue>
#include <vector>
using namespace std;

// ============================
// CLASE CLIENTE
// ============================
// Almacena los datos personales del cliente
class Cliente {
private:
    string nombre;
    string telefono;
    string email;

public:
    // Constructor
    Cliente(string nom = "", string tel = "", string em = "") 
        : nombre(nom), telefono(tel), email(em) {}
    
    // Getters
    string getNombre() const { return nombre; }
    string getTelefono() const { return telefono; }
    string getEmail() const { return email; }
    
    // Setters
    void setNombre(string nom) { nombre = nom; }
    void setTelefono(string tel) { telefono = tel; }
    void setEmail(string em) { email = em; }
    
    // Mostrar información del cliente
    void mostrar() const {
        cout << "Cliente: " << nombre << endl;
        cout << "Telefono: " << telefono << endl;
        cout << "Email: " << email << endl;
    }
};

// ============================
// CLASE VEHICULO
// ============================
// Almacena los datos del vehículo del cliente
class Vehiculo {
private:
    string patente;
    string marca;
    string modelo;
    int anio;

public:
    // Constructor
    Vehiculo(string pat = "", string mar = "", string mod = "", int an = 0)
        : patente(pat), marca(mar), modelo(mod), anio(an) {}
    
    // Getters
    string getPatente() const { return patente; }
    string getMarca() const { return marca; }
    string getModelo() const { return modelo; }
    int getAnio() const { return anio; }
    
    // Setters
    void setPatente(string pat) { patente = pat; }
    void setMarca(string mar) { marca = mar; }
    void setModelo(string mod) { modelo = mod; }
    void setAnio(int an) { anio = an; }
    
    // Mostrar información del vehículo
    void mostrar() const {
        cout << "Vehiculo: " << marca << " " << modelo << " (" << anio << ")" << endl;
        cout << "Patente: " << patente << endl;
    }
};

// ============================
// CLASE SERVICE
// ============================
// Almacena los datos del servicio a realizar
class Service {
private:
    string tipoServicio;  // Ej: "Cambio de aceite", "Alineación", etc.
    string descripcion;
    double precio;
    bool completado;

public:
    // Constructor
    Service(string tipo = "", string desc = "", double prec = 0.0)
        : tipoServicio(tipo), descripcion(desc), precio(prec), completado(false) {}
    
    // Getters
    string getTipoServicio() const { return tipoServicio; }
    string getDescripcion() const { return descripcion; }
    double getPrecio() const { return precio; }
    bool isCompletado() const { return completado; }
    
    // Setters
    void setTipoServicio(string tipo) { tipoServicio = tipo; }
    void setDescripcion(string desc) { descripcion = desc; }
    void setPrecio(double prec) { precio = prec; }
    void setCompletado(bool comp) { completado = comp; }
    
    // Mostrar información del servicio
    void mostrar() const {
        cout << "Servicio: " << tipoServicio << endl;
        cout << "Descripcion: " << descripcion << endl;
        cout << "Precio: $" << precio << endl;
        cout << "Estado: " << (completado ? "COMPLETADO" : "PENDIENTE") << endl;
    }
};

// ============================
// CLASE FICHA DE ATENCION
// ============================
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
    FichaAtencion(Cliente cli, Vehiculo veh, Service serv)
        : cliente(cli), vehiculo(veh), servicio(serv) {
        numeroFicha = ++contadorFichas;  // Asignar número de ficha único
    }
    
    // Getters
    int getNumeroFicha() const { return numeroFicha; }
    Cliente& getCliente() { return cliente; }
    Vehiculo& getVehiculo() { return vehiculo; }
    Service& getServicio() { return servicio; }
    
    // Mostrar ficha completa
    void mostrar() const {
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
};

// Inicializar el contador estático
int FichaAtencion::contadorFichas = 0;

// ============================
// CLASE SISTEMA DE ATENCION
// ============================
// Gestiona todo el sistema: cola de espera y servicios realizados
class SistemaAtencion {
private:
    queue<FichaAtencion> colaEspera;           // Cola FIFO para fichas pendientes
    vector<FichaAtencion> serviciosRealizados; // Lista de servicios completados

public:
    // 1. CREAR FICHA DE ATENCION
    // Crea una nueva ficha y la agrega a la cola de espera
    void crearFicha() {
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
    void atenderServicio() {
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
    void cargarFicha() {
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
    void mostrarFicha() {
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
    void mostrarListadoServicios() {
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
    void mostrarColaEspera() {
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
};

// ============================
// FUNCION PRINCIPAL (MENU)
// ============================
int main() {
    SistemaAtencion sistema;
    int opcion;
    
    do {
        cout << "\n========================================" << endl;
        cout << "SISTEMA DE ATENCION DE NEUMATICOS" << endl;
        cout << "========================================" << endl;
        cout << "1. Crear Ficha de Atencion" << endl;
        cout << "2. Atender Servicio (por orden de llegada)" << endl;
        cout << "3. Cargar/Modificar Ficha de Atencion" << endl;
        cout << "4. Mostrar Ficha de Atencion" << endl;
        cout << "5. Mostrar Listado de Servicios Realizados" << endl;
        cout << "6. Mostrar Cola de Espera" << endl;
        cout << "0. Salir" << endl;
        cout << "========================================" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        
        switch (opcion) {
            case 1:
                sistema.crearFicha();
                break;
            case 2:
                sistema.atenderServicio();
                break;
            case 3:
                sistema.cargarFicha();
                break;
            case 4:
                sistema.mostrarFicha();
                break;
            case 5:
                sistema.mostrarListadoServicios();
                break;
            case 6:
                sistema.mostrarColaEspera();
                break;
            case 0:
                cout << "\n¡Gracias por usar el sistema!" << endl;
                break;
            default:
                cout << "\nOpcion invalida. Intente nuevamente." << endl;
        }
        
    } while (opcion != 0);
    
    return 0;
}
