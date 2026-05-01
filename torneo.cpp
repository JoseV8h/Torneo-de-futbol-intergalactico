#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>

using namespace std;

struct Equipo {
    string nombre;
    int partidosJugados;
    int partidosGanados;
    int partidosEmpatados;
    int partidosPerdidos;
    int puntos;
};

// --- FUNCIONES DE LÓGICA ---
void reconstruirDatos(Equipo equipos[], int total) {
    for (int i = 0; i < total; i++) {
        // PE = Puntos - (PG * 3)
        equipos[i].partidosEmpatados = equipos[i].puntos - (equipos[i].partidosGanados * 3);
        // PP = PJ - PG - PE
        equipos[i].partidosPerdidos = equipos[i].partidosJugados - equipos[i].partidosGanados - equipos[i].partidosEmpatados;
    }
}
bool verificarConsistencia(Equipo e) {
    bool puntosOK = (e.puntos == (e.partidosGanados * 3 + e.partidosEmpatados));
    bool partidosOK = (e.partidosJugados == (e.partidosGanados + e.partidosEmpatados + e.partidosPerdidos));
    return puntosOK && partidosOK;
}

void mostrarTabla(Equipo equipos[], int total) {
    cout << "\n" << setw(25) << left << "EQUIPO" << "| PJ | PG | PE | PP | PTS" << endl;
    cout << "---------------------------------------------------------" << endl;
    for (int i = 0; i < total; i++) {
        cout << setw(25) << left << equipos[i].nombre << "| " 
             << setw(2) << equipos[i].partidosJugados << " | "
             << setw(2) << equipos[i].partidosGanados << " | "
             << setw(2) << equipos[i].partidosEmpatados << " | "
             << setw(2) << equipos[i].partidosPerdidos << " | "
             << setw(3) << equipos[i].puntos << endl;
    }
}

void ordenarEquipos(Equipo equipos[], int total, bool mayorAMenor) {
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            bool condicion = mayorAMenor ? (equipos[j].puntos < equipos[j + 1].puntos) : (equipos[j].puntos > equipos[j + 1].puntos);
            if (condicion) {
                Equipo temp = equipos[j];
                equipos[j] = equipos[j + 1];
                equipos[j + 1] = temp;
            }
        }
    }
}

void buscarEquipo(Equipo equipos[], int total) {
    string busqueda;
    cout << "\nIngrese el nombre del equipo a buscar: ";
    cin.ignore();
    getline(cin, busqueda);
    
    // Convertimos lo que el usuario escribio a minusculas
    for(int i = 0; i < busqueda.length(); i++) busqueda[i] = tolower(busqueda[i]);
    
    bool encontrado = false;
    for (int i = 0; i < total; i++) {
        // Tambien convertimos temporalmente el nombre del equipo a minusculas para comparar
        string nombreEquipoMin = equipos[i].nombre;
        for(int j = 0; j < nombreEquipoMin.length(); j++) nombreEquipoMin[j] = tolower(nombreEquipoMin[j]);

        if (nombreEquipoMin == busqueda) {
            cout << "\n--- INFORMACION DE " << equipos[i].nombre << " ---" << endl;
            cout << "Partidos Jugados: " << equipos[i].partidosJugados << endl;
            cout << "Ganados: " << equipos[i].partidosGanados << endl;
            cout << "Empatados: " << equipos[i].partidosEmpatados << endl;
            cout << "Perdidos: " << equipos[i].partidosPerdidos << endl;
            cout << "Puntos: " << equipos[i].puntos << endl;
            encontrado = true;
            break;
        }
    }
    if (!encontrado) cout << "\nEquipo no encontrado. Verifique la ortografia." << endl;
}

void equipoMasEmpatador(Equipo equipos[], int total) {
    int maxEmpates = -1;
    int indice = 0;
    for (int i = 0; i < total; i++) {
        if (equipos[i].partidosEmpatados > maxEmpates) {
            maxEmpates = equipos[i].partidosEmpatados;
            indice = i;
        }
    }
    cout << "\nEl equipo que mas ha empatado es: " << equipos[indice].nombre 
         << " con " << equipos[indice].partidosEmpatados << " empates." << endl;
}

int main() {
    int totalEquipos = 16;
    int contadorNuevos = 0;

    Equipo equipos[20] = {
        {"Andromeda FC",12,4,0,0,13}, {"Vulcano Academia",11,2,0,0,10},
        {"Orion Confederacion",11,4,0,0,14}, {"Sirio Estrellas",10,6,0,0,20},
        {"Caronte Titanes",11,1,0,0,6}, {"Quiron Cometas",10,5,0,0,17},
        {"Pegaso Pulsares",11,7,0,0,24}, {"Osos Cosmicos",11,5,0,0,18},
        {"Via Lactea Nomadas",11,6,0,0,20}, {"Leonidas FC",11,5,0,0,16},
        {"Cangrejo Fortaleza",11,4,0,0,16}, {"Cefeo Cumulo",11,3,0,0,14},
        {"Atletico Interestelar",11,4,0,0,16}, {"Deportivo Galactico",11,2,0,0,8},
        {"Estrella Estelar",11,5,0,0,17}, {"Inter Galaxia",10,2,0,0,10}
    };

    reconstruirDatos(equipos, totalEquipos);

    int opcion;
    do {
        cout << "\n================================";
        cout << "\n  MENU TORNEO INTERGALACTICO";
        cout << "\n================================";
        cout << "\n1. Tabla (Puntos Mayor a Menor)";
        cout << "\n2. Tabla (Puntos Menor a Mayor)";
        cout << "\n3. Equipo mas empatador";
        cout << "\n4. Buscar informacion de equipo";
        cout << "\n5. Agregar nuevo equipo";
        cout << "\n6. Salir";
        cout << "\nSeleccione una opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1:
                ordenarEquipos(equipos, totalEquipos, true);
                mostrarTabla(equipos, totalEquipos);
                break;
            case 2:
                ordenarEquipos(equipos, totalEquipos, false);
                mostrarTabla(equipos, totalEquipos);
                break;
            case 3:
                equipoMasEmpatador(equipos, totalEquipos);
                break;
            case 4:
                buscarEquipo(equipos, totalEquipos);
                break;
            case 5:
                if (contadorNuevos < 4) {
                    Equipo n;
                    cout << "\n--- REGISTRO DE NUEVO EQUIPO ---" << endl;
                    cout << "Nombre: "; cin.ignore(); getline(cin, n.nombre);
                    cout << "Partidos Jugados: "; cin >> n.partidosJugados;
                    cout << "Ganados: "; cin >> n.partidosGanados;
                    cout << "Empatados: "; cin >> n.partidosEmpatados;
                    cout << "Perdidos: "; cin >> n.partidosPerdidos;
                    cout << "Puntos: "; cin >> n.puntos;

                    if (verificarConsistencia(n)) {
                        equipos[totalEquipos] = n;
                        totalEquipos++;
                        contadorNuevos++;
                        cout << "\n[!] Equipo agregado con exito." << endl;
                    } else {
                        cout << "\n[X] ERROR: Datos inconsistentes. Verifique puntos y partidos." << endl;
                    }
                } else {
                    cout << "\n[!] Limite de 4 equipos nuevos alcanzado." << endl;
                }
                break;
            case 6: cout << "\nSaliendo del sistema..." << endl; break;
            default: cout << "\nOpcion no valida." << endl;
        }
    } while (opcion != 6);

    return 0;
}
