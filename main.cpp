#include <iostream>
#include "include/SistemaAtencion.h"

using namespace std;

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
