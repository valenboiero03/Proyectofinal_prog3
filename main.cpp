#include <iostream>
#include <ctime>
#include "Funciones.h"

using namespace std;

int main()
{
    map<string, vector<Partido> > partidosencompeticion;
    clock_t begin, end;
    double elapsed_secs;

    cout << "Comenzando a medir Tiempo\n"
         << endl;
    begin = clock();

    int opcion;
    Guardardatos(partidosencompeticion);

    do
    {
        cout << "----- Menu -----" << endl;
        cout << "1. Mostrar los primeros 5 partidos con mayor cantidad de goles." << endl;
        cout << "2. Mostrar goles totales a favor y en contra de un equipo por competicion." << endl;
        cout << "3. Mostrar promedio de goles a favor y en contra de un equipo por competicion." << endl;
        cout << "4. Mostrar cantidad total de derrotas y triunfos de un equipo por competicion." << endl;
        cout << "5. Mostrar fecha con mas y menos goles de un equipo por competicion." << endl;
        cout << "6. Mostrar competicion con mas goles convertidos." << endl;
        cout << "7. Mostrar el equipo con mas y menos goles convertidos en todas las competiciones y por competicion." << endl;
        cout << "8. Modificacion de datos y reprocesamiento." << endl;
        cout << "9. Todos los resultados de un equipo y competicion especifica." << endl;
        cout << "10. Resultados de un equipo entre dos fechas." << endl;
        cout << "11. Comparaicon de rendimineto general." << endl;
        cout << "12. Comparacion de rendimiento particular." << endl;
        cout << "13. Umbral." << endl;
        cout << "14. Salir" << endl;
        cout << "Elige una opcion: ";

        cin >> opcion;
        cin.ignore();
        cin.clear();
        switch (opcion)
        {
        case 1:
            Obtener5partidos(partidosencompeticion);
            break;
        case 2:
            Mostrargolestotalesequipo(partidosencompeticion);
            break;
        case 3:
            Mostrarpromediogolesequipos(partidosencompeticion);
            break;
        case 4:
            Totalderrytriun(partidosencompeticion);
            break;
        case 5:
            Fechamasymenosgoles(partidosencompeticion);
            break;
        case 6:
            CompeticionMasgolesconvertidos(partidosencompeticion);
            break;
        case 7:
            equipoConMasYMenosGoles(partidosencompeticion);
            break;
        case 8:
            ModificarDatosMenu(partidosencompeticion);
            break;
        case 9:
            ResultadosEquipoCompeticion(partidosencompeticion);
            break;
        case 10:
            ResultadosEntreFechas(partidosencompeticion);
            break;
        case 11:
            CompararRendimientoEquipos(partidosencompeticion);
            break;
        case 12:
            CompararRendimientoParticular(partidosencompeticion);
            break;
        case 13:
            FiltrarEquiposPorPromedioGoles(partidosencompeticion);
            break;
        case 14:
            cout << "Total de condicionales ejecutados: " << contadorCondicionales << endl;
            end = clock(); // Uso de end después de haberlo declarado afuera
            elapsed_secs = static_cast<double>(end - begin) / CLOCKS_PER_SEC;

            cout << "Tiempo de ejecucion en segundos: " << elapsed_secs << "\n"
                 << endl;
            cout << "Saliendo del programa..." << endl;
            return 0;
        default:
            cout << "Opcion no valida, por favor intenta de nuevo." << endl;
        }

    } while (opcion != 14);
}