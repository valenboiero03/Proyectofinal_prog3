#include "Funciones.h"

unsigned long long contadorCondicionales = 0;

void Guardardatos(map<string, vector<Partido> > &PartidosEnCompeticion)
{
    ifstream archivo("Base_Datos_COMA.csv");
    string linea;

    if (!archivo.is_open())
    {
        contadorCondicionales++;
        cerr << "El archivo no existe o no se pudo abrir." << endl;
        return;
    }

    char bom[3];
    archivo.read(bom, 3);
    if (!(bom[0] == char(0xEF) && bom[1] == char(0xBB) && bom[2] == char(0xBF)))
    {
        contadorCondicionales++;
        archivo.seekg(0);
    }

    while (getline(archivo, linea))
    {
        contadorCondicionales++;
        stringstream ss(linea);
        string jornada, fecha, equipolocal, goleslocalStr, golesvisitanteStr, equipovisitante, competicion;
        int goleslocal = 0, golesvisitante = 0;

        // Leer cada valor separado por comas
        getline(ss, jornada, ',');
        getline(ss, fecha, ',');
        getline(ss, equipolocal, ',');
        getline(ss, goleslocalStr, ',');
        getline(ss, golesvisitanteStr, ',');
        getline(ss, equipovisitante, ',');
        getline(ss, competicion, ',');

        try
        {
            goleslocal = stoi(goleslocalStr);
            golesvisitante = stoi(golesvisitanteStr);
        }
        catch (invalid_argument &e)
        {
            contadorCondicionales++;
            cout << "Error en la linea: " << linea << endl;
            continue;
        }

        Partido p = {jornada, fecha, equipolocal, equipovisitante, competicion, goleslocal, golesvisitante, goleslocal + golesvisitante};

        PartidosEnCompeticion[competicion].push_back(p);
    }

    archivo.close();
}

/* Funcion herramienta de utilidad para uso de otras funciones (Compara los partidos). */

bool Compararpartidos(const Partido &a, const Partido &b)
{
    if (a.golestotal == b.golestotal)
    {
        contadorCondicionales++;
        return a.fecha > b.fecha;
    }
    return a.golestotal > b.golestotal;
}




/*______________________________Opciones Menu base________________________________________________*/

/*  Punto 1). Los primeros 5 partidos con mayor cantidad de goles. */

void Obtener5partidos(const map<string, vector<Partido> >& partidosPorCompeticion) {
    for (const auto& entrada : partidosPorCompeticion) {
        contadorCondicionales++;
        const string& competicion = entrada.first;
        const vector<Partido>& partidos = entrada.second;

        // Crear una cola de prioridad para almacenar los partidos con prioridad por la cantidad de goles
        ColaPrioridad<Partido> colaPartidos;

        // Encolar todos los partidos en la cola con prioridad basada en el número de goles
        for (const auto& partido : partidos) {
            contadorCondicionales++;
            colaPartidos.encolarPrioridad(partido, -partido.golestotal); // Usamos prioridad negativa para que los de mayor goles estén primero
        }

        cout << "Top 5 partidos en la competicion: " << competicion << endl;

        // Extraer los primeros cinco partidos con la mayor cantidad de goles
        for (int i = 0; i < 5 && !colaPartidos.esVacia(); ++i) {
            contadorCondicionales++;
            Partido partido = colaPartidos.desencolar();
            cout << partido.fecha << " - " << partido.equipolocal << " vs " << partido.equipovisitante
                 << " Goles: " << partido.goleslocal << "-" << partido.golesvisitante
                 << " Total: " << partido.golestotal << endl;
        }
        cout << endl;
    }
}

/*  Punto 2). Los goles totales a favor y en contra de cada equipo por competición. */

void Mostrargolestotalesequipo(const map<string, vector<Partido> >& PartidosEnCompeticion) {
    string equipoBuscado;
    cout << "Ingrese el nombre del equipo: ";
    getline(cin, equipoBuscado);

    map<string, pair<int, int>> golesEquipoPorCompeticion; // <Competición, <Goles a favor, Goles en contra>>

    for (const auto& [competicion, partidos] : PartidosEnCompeticion) {
        contadorCondicionales++;
        int golesAFavor = 0, golesEnContra = 0;

        for (const auto& partido : partidos) {
            contadorCondicionales++;
            if (partido.equipolocal == equipoBuscado) {
                contadorCondicionales++;
                golesAFavor += partido.goleslocal;
                golesEnContra += partido.golesvisitante;
            } else if (partido.equipovisitante == equipoBuscado) {
                contadorCondicionales++;
                golesAFavor += partido.golesvisitante;
                golesEnContra += partido.goleslocal;
            }
        }

        if (golesAFavor > 0 || golesEnContra > 0) {
            contadorCondicionales++;
            golesEquipoPorCompeticion[competicion] = {golesAFavor, golesEnContra};
        }
    }

    if (golesEquipoPorCompeticion.empty()) {
        contadorCondicionales++;
        cout << "No se encontraron datos para el equipo " << equipoBuscado << endl;
    } else {
        contadorCondicionales++;
        cout << "Goles a favor y en contra para el equipo " << equipoBuscado << ":" << endl;
        for (const auto& [competicion, goles] : golesEquipoPorCompeticion) {
            cout << "  Competencia: " << competicion << endl;
            cout << "    Goles a favor: " << goles.first << endl;
            cout << "    Goles en contra: " << goles.second << endl;
        }
    }
}

/*  Punto 3). Promedio de goles a favor y en contra de cada equipo por competición. */

void Mostrarpromediogolesequipos(const map<string, vector<Partido> >& PartidosEnCompeticion) {
    string equipoBuscado;
    cout << "Ingrese el nombre del equipo: ";
    getline(cin, equipoBuscado);

    map<string, pair<double, double>> promedioGolesEquipoPorCompeticion; // <Competición, <Promedio Goles a favor, Promedio Goles en contra>>
    map<string, int> totalPartidosPorCompeticion; // <Competición, Total de partidos jugados>

    for (const auto& [competicion, partidos] : PartidosEnCompeticion) {
        contadorCondicionales++;
        int golesAFavor = 0, golesEnContra = 0, totalPartidos = 0;

        for (const auto& partido : partidos) {
            contadorCondicionales++;
            if (partido.equipolocal == equipoBuscado) {
                contadorCondicionales++;
                golesAFavor += partido.goleslocal;
                golesEnContra += partido.golesvisitante;
                totalPartidos++;
            } else if (partido.equipovisitante == equipoBuscado) {
                contadorCondicionales++;
                golesAFavor += partido.golesvisitante;
                golesEnContra += partido.goleslocal;
                totalPartidos++;
            }
        }

        if (totalPartidos > 0) {
            contadorCondicionales++;
            promedioGolesEquipoPorCompeticion[competicion] = {
                static_cast<double>(golesAFavor) / totalPartidos,
                static_cast<double>(golesEnContra) / totalPartidos
            };
            totalPartidosPorCompeticion[competicion] = totalPartidos;
        }
    }

    if (promedioGolesEquipoPorCompeticion.empty()) {
        contadorCondicionales++;
        cout << "No se encontraron datos para el equipo " << equipoBuscado << endl;
    } else {
        contadorCondicionales++;
        cout << "Promedio de goles a favor y en contra para el equipo " << equipoBuscado << ":" << endl;
        for (const auto& [competicion, promedios] : promedioGolesEquipoPorCompeticion) {
            cout << "  Competencia: " << competicion << endl;
            cout << "    Promedio de goles a favor: " << promedios.first << endl;
            cout << "    Promedio de goles en contra: " << promedios.second << endl;
        }
    }
}

/*  Punto 4). La cantidad total de derrotas y de triunfos de cada equipo por competición. */

void Totalderrytriun(const map<string, vector<Partido> >& PartidosEnCompeticion) {
    map<string, map<string, Estadisticas> > estadisticasEquipos; // [equipo][competicion]

    for (const auto& entrada : PartidosEnCompeticion) {
        contadorCondicionales++;
        const string& competicion = entrada.first;
        const vector<Partido>& partidos = entrada.second;

        for (const auto& partido : partidos) {
            contadorCondicionales++;
            if (partido.goleslocal > partido.golesvisitante) {
                contadorCondicionales++;
                estadisticasEquipos[partido.equipolocal][competicion].triunfos++;
                estadisticasEquipos[partido.equipovisitante][competicion].derrotas++;
            } else if (partido.goleslocal < partido.golesvisitante) {
                contadorCondicionales++;
                estadisticasEquipos[partido.equipolocal][competicion].derrotas++;
                estadisticasEquipos[partido.equipovisitante][competicion].triunfos++;
            }
        }
    }

    string equipo;
    cout << "Ingrese el nombre del equipo para ver sus triunfos y derrotas por competicion: ";
    getline(cin, equipo);

    // Limpia el flujo de entrada para evitar errores o residuos
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    auto it = estadisticasEquipos.find(equipo);
    if (it == estadisticasEquipos.end()) {
        contadorCondicionales++;
        cout << "No se encontraron datos para el equipo " << equipo << ".\n";
        return;
    }

    cout << "Estadísticas de triunfos y derrotas para el equipo " << equipo << ":\n";
    for (const auto& comp : it->second) {
        cout << "Competencia: " << comp.first << "\n";
        cout << "    Triunfos: " << comp.second.triunfos << "\n";
        cout << "    Derrotas: " << comp.second.derrotas << "\n";
    }
    cout << endl;
}

/*  Punto 5). La fecha con más goles y la fecha con menos goles de cada equipo por competición. */

void Fechamasymenosgoles(const map<string, vector<Partido> >& PartidosEnCompeticion) {
    string equipoBuscado;
    cout << "Ingrese el nombre del equipo: ";
    getline(cin, equipoBuscado);

    map<string, pair<Partido, Partido>> fechasGolesPorCompeticion; // Competicion -> (Partido con más goles, Partido con menos goles)

    for (const auto& [competicion, partidos] : PartidosEnCompeticion) {
        contadorCondicionales++;
        bool equipoEncontrado = false;
        Partido partidoMasGoles, partidoMenosGoles;
        int maxGoles = -1, minGoles = INT_MAX;

        for (const auto& partido : partidos) {
            contadorCondicionales++;
            int golesEquipo = 0;
            if (partido.equipolocal == equipoBuscado) {
                contadorCondicionales++;
                golesEquipo = partido.goleslocal;
            } else if (partido.equipovisitante == equipoBuscado) {
                contadorCondicionales++;
                golesEquipo = partido.golesvisitante;
            } else {
                continue;
            }

            equipoEncontrado = true;

            if (golesEquipo > maxGoles) {
                contadorCondicionales++;
                maxGoles = golesEquipo;
                partidoMasGoles = partido;
            }
            if (golesEquipo < minGoles) {
                contadorCondicionales++;
                minGoles = golesEquipo;
                partidoMenosGoles = partido;
            }
        }

        if (equipoEncontrado) {
            contadorCondicionales++;
            fechasGolesPorCompeticion[competicion] = {partidoMasGoles, partidoMenosGoles};
        }
    }

    if (fechasGolesPorCompeticion.empty()) {
        contadorCondicionales++;
        cout << "No se encontraron datos para el equipo " << equipoBuscado << endl;
    } else {
        contadorCondicionales++;
        cout << "Fechas con más y menos goles para " << equipoBuscado << ":" << endl;
        for (const auto& [competicion, partidos] : fechasGolesPorCompeticion) {
            cout << "  Competencia: " << competicion << endl;
            cout << "    Fecha con más goles: " << partidos.first.fecha << " con " << partidos.first.golestotal << " goles" << endl;
            cout << "    Fecha con menos goles: " << partidos.second.fecha << " con " << partidos.second.golestotal << " goles" << endl;
        }
    }
}

/*  Punto 6). La competición con más goles convertidos. */

void CompeticionMasgolesconvertidos(const map<string, vector<Partido> >& PartidosEnCompeticion) {

    unordered_map<string, int> golesTotalesPorEquipo;
    map<string, pair<string, string> > equiposPorCompeticion; // competicion -> (equipo_mas_goles, equipo_menos_goles)
    map<string, pair<int, int> > golesPorCompeticion; // competicion -> (max_goles, min_goles)

    for (const auto& entrada : PartidosEnCompeticion) {
        contadorCondicionales++;
        const string& competicion = entrada.first;
        const vector<Partido>& partidos = entrada.second;

        unordered_map<string, int> golesPorEquipo;
        for (const Partido& partido : partidos) {
            golesPorEquipo[partido.equipolocal] += partido.goleslocal;
            golesPorEquipo[partido.equipovisitante] += partido.golesvisitante;
            golesTotalesPorEquipo[partido.equipolocal] += partido.goleslocal;
            golesTotalesPorEquipo[partido.equipovisitante] += partido.golesvisitante;
        }

        // Encontrar el equipo con más y menos goles en la competición
        string equipoMasGoles, equipoMenosGoles;
        int maxGoles = -1, minGoles = INT_MAX;
        for (const auto& equipo : golesPorEquipo) {
            if (equipo.second > maxGoles) {
                contadorCondicionales++;
                maxGoles = equipo.second;
                equipoMasGoles = equipo.first;
            }
            if (equipo.second < minGoles) {
                contadorCondicionales++;
                minGoles = equipo.second;
                equipoMenosGoles = equipo.first;
            }
        }
        equiposPorCompeticion[competicion] = {equipoMasGoles, equipoMenosGoles};
        golesPorCompeticion[competicion] = {maxGoles, minGoles};
    }

    // Imprimir resultados por competición
    cout << "Equipos con mas y menos goles por competicion:" << endl;
    for (const auto& entrada : equiposPorCompeticion) {
        cout << "Competicion: " << entrada.first << endl;
        cout << "   Equipo con mas goles: " << entrada.second.first
             << " con " << golesPorCompeticion[entrada.first].first << " goles" << endl;
        cout << "   Equipo con menos goles: " << entrada.second.second
             << " con " << golesPorCompeticion[entrada.first].second << " goles" << endl;
    }

    // Encontrar el equipo con más y menos goles en todas las competiciones
    string equipoMasGolesTotal, equipoMenosGolesTotal;
    int maxGolesTotal = -1, minGolesTotal = INT_MAX;
    for (const auto& equipo : golesTotalesPorEquipo) {
        if (equipo.second > maxGolesTotal) {
            contadorCondicionales++;
            maxGolesTotal = equipo.second;
            equipoMasGolesTotal = equipo.first;
        }
        if (equipo.second < minGolesTotal) {
            contadorCondicionales++;
            minGolesTotal = equipo.second;
            equipoMenosGolesTotal = equipo.first;
        }
    }

    // Imprimir resultados totales
    cout << "\nEquipos con mas y menos goles en todas las competiciones:" << endl;
    cout << "   Equipo con mas goles: " << equipoMasGolesTotal << " con " << maxGolesTotal << " goles" << endl;
    cout << "   Equipo con menos goles: " << equipoMenosGolesTotal << " con " << minGolesTotal << " goles" << endl;
}

/*  Punto 7). El equipo con más goles convertidos y el equipo con menos goles convertidos de todas las competiciones y por competición. */

void equipoConMasYMenosGoles(const map<string, vector<Partido> >& partidosPorCompeticion) {
    // Estructura para almacenar los goles por equipo y competición
    map<string, map<string, int> > golesPorEquipoPorCompeticion; // {competicion -> {equipo -> totalGoles}}

    // Recorremos todos los partidos para sumar goles
    for (const auto& entrada : partidosPorCompeticion) {
        contadorCondicionales++;
        const string& competicion = entrada.first;
        const vector<Partido>& partidos = entrada.second;

        for (const auto& partido : partidos) {
            contadorCondicionales++;
            // Sumar goles para el equipo local
            golesPorEquipoPorCompeticion[competicion][partido.equipolocal] += partido.goleslocal;
            // Sumar goles para el equipo visitante
            golesPorEquipoPorCompeticion[competicion][partido.equipovisitante] += partido.golesvisitante;
        }
    }

    // Recorrer cada competición para encontrar los equipos con más y menos goles
    for (const auto& entrada : golesPorEquipoPorCompeticion) {
        contadorCondicionales++;
        const string& competicion = entrada.first;
        const auto& golesPorEquipo = entrada.second;

        // Colas de prioridad para el equipo con más y menos goles
        ColaPrioridad<EquipoGoles> maxGoles;
        ColaPrioridad<EquipoGoles> minGoles;

        // Llenar las colas de prioridad con datos de goles de cada equipo
        for (const auto& equipoGoles : golesPorEquipo) {
            contadorCondicionales++;
            const string& equipo = equipoGoles.first;
            int goles = equipoGoles.second;

            // Encolar en la cola de máximos con prioridad inversa (mayores goles tienen prioridad más baja)
            maxGoles.encolarPrioridad(EquipoGoles(equipo, goles, competicion), -goles);

            // Encolar en la cola de mínimos con prioridad normal (menores goles tienen prioridad más alta)
            minGoles.encolarPrioridad(EquipoGoles(equipo, goles, competicion), goles);
        }

        // Mostrar resultados para la competición
        cout << "Competicion: " << competicion << endl;

        // Equipo con más goles
        if (!maxGoles.esVacia()) {
            contadorCondicionales++;
            EquipoGoles equipoMaxGoles = maxGoles.peek();
            cout << "Equipo con mas goles: " << equipoMaxGoles.equipo << " con " << equipoMaxGoles.goles << " goles." << endl;
        } else {
            cout << "No hay datos para el equipo con mas goles en esta competician." << endl;
        }

        // Equipo con menos goles
        if (!minGoles.esVacia()) {
            contadorCondicionales++;
            EquipoGoles equipoMinGoles = minGoles.peek();
            cout << "Equipo con menos goles: " << equipoMinGoles.equipo << " con " << equipoMinGoles.goles << " goles." << endl;
        } else {
            contadorCondicionales++;
            cout << "No hay datos para el equipo con menos goles en esta competicion." << endl;
        }

        cout << endl;
    }
}



/*______________________________Opciones Submenu________________________________________________*/

void AgregarPartido(map<string, vector<Partido> > &PartidosEnCompeticion)
{
    Partido nuevoPartido;
    cout << "Ingrese la jornada: ";
    getline(cin, nuevoPartido.jornada);
    cout << "Ingrese la fecha (D/M/YYYY): ";
    getline(cin, nuevoPartido.fecha);
    cout << "Ingrese el equipo local: ";
    getline(cin, nuevoPartido.equipolocal);
    cout << "Ingrese los goles del equipo local: ";
    cin >> nuevoPartido.goleslocal;
    cin.ignore();
    cout << "Ingrese el equipo visitante: ";
    getline(cin, nuevoPartido.equipovisitante);
    cout << "Ingrese los goles del equipo visitante: ";
    cin >> nuevoPartido.golesvisitante;
    cin.ignore();
    cout << "Ingrese la competición: ";
    getline(cin, nuevoPartido.competicion);

    nuevoPartido.golestotal = nuevoPartido.goleslocal + nuevoPartido.golesvisitante;
    PartidosEnCompeticion[nuevoPartido.competicion].push_back(nuevoPartido);

    cout << "Partido agregado correctamente." << endl;
}

void EliminarPartido(map<string, vector<Partido> > &PartidosEnCompeticion)
{
    string competicion, fecha, equipoLocal, equipoVisitante;
    cout << "Ingrese la competición del partido a eliminar: ";
    getline(cin, competicion);
    cout << "Ingrese la fecha del partido a eliminar (D/M/YYYY): ";
    getline(cin, fecha);
    cout << "Ingrese el equipo local: ";
    getline(cin, equipoLocal);
    cout << "Ingrese el equipo visitante: ";
    getline(cin, equipoVisitante);

    auto &partidos = PartidosEnCompeticion[competicion];
    auto it = remove_if(partidos.begin(), partidos.end(), [&](const Partido &p)
                        { return p.fecha == fecha && p.equipolocal == equipoLocal && p.equipovisitante == equipoVisitante; });

    if (it != partidos.end())
    {
        partidos.erase(it, partidos.end());
        cout << "Partido eliminado correctamente." << endl;
    }
    else
    {
        cout << "No se encontró el partido especificado." << endl;
    }
}

void ModificarPartido(map<string, vector<Partido> > &PartidosEnCompeticion)
{

    string competicion, fecha, equipoLocal, equipoVisitante;
    cout << "Ingrese la competición del partido a modificar: ";
    getline(cin, competicion);
    cout << "Ingrese la fecha del partido a modificar (D/M/YYYY): ";
    getline(cin, fecha);
    cout << "Ingrese el equipo local: ";
    getline(cin, equipoLocal);
    cout << "Ingrese el equipo visitante: ";
    getline(cin, equipoVisitante);

    auto &partidos = PartidosEnCompeticion[competicion];
    auto it = find_if(partidos.begin(), partidos.end(), [&](const Partido &p)
                      { return p.fecha == fecha && p.equipolocal == equipoLocal && p.equipovisitante == equipoVisitante; });

    if (it != partidos.end())
    {
        Partido &partido = *it;
        cout << "Modificar los campos. Dejar vacío para no cambiar el valor." << endl;

        string input;
        cout << "Nueva jornada (actual: " << partido.jornada << "): ";
        getline(cin, input);
        if (!input.empty())
            partido.jornada = input;

        cout << "Nueva fecha (actual: " << partido.fecha << "): ";
        getline(cin, input);
        if (!input.empty())
            partido.fecha = input;

        cout << "Nuevo equipo local (actual: " << partido.equipolocal << "): ";
        getline(cin, input);
        if (!input.empty())
            partido.equipolocal = input;

        cout << "Nuevos goles del equipo local (actual: " << partido.goleslocal << "): ";
        getline(cin, input);
        if (!input.empty())
            partido.goleslocal = stoi(input);

        cout << "Nuevo equipo visitante (actual: " << partido.equipovisitante << "): ";
        getline(cin, input);
        if (!input.empty())
            partido.equipovisitante = input;

        cout << "Nuevos goles del equipo visitante (actual: " << partido.golesvisitante << "): ";
        getline(cin, input);
        if (!input.empty())
            partido.golesvisitante = stoi(input);

        cout << "Nueva competición (actual: " << partido.competicion << "): ";
        getline(cin, input);
        if (!input.empty())
            partido.competicion = input;

        partido.golestotal = partido.goleslocal + partido.golesvisitante;

        cout << "Partido modificado correctamente." << endl;
    }
    else
    {
        cout << "No se encontró el partido especificado." << endl;
    }
}

/*______________________________________________________________________________________________*/





/*__________________________Funciones Consultas dinámicas________________________________________*/

string toLowerCase(const string &str)
{
    string lowerStr = str;
    transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(), ::tolower);
    return lowerStr;
}

// Función para eliminar espacios adicionales y reducir espacios entre palabras
string trimAndReduceSpaces(const string &str)
{
    stringstream ss;
    bool inWord = false;

    for (char c : str)
    {
        contadorCondicionales++;
        if (!isspace(c))
        {
            contadorCondicionales++;
            ss << c;
            inWord = true;
        }
        else if (inWord)
        {
            contadorCondicionales++;
            // Añade un solo espacio al encontrar espacios consecutivos
            ss << ' ';
            inWord = false;
        }
    }

    string result = ss.str();
    // Elimina el espacio final si existe
    if (!result.empty() && result.back() == ' ')
    {
        contadorCondicionales++;
        result.pop_back();
    }

    return result;
}

// Función para mostrar resultados de un equipo en una competición
void ResultadosEquipoCompeticion(const map<string, vector<Partido> > &partidosencompeticion)
{
    string equipo, competicion;

    cout << "Ingrese el nombre del equipo: ";
    getline(cin >> ws, equipo);
    equipo = trimAndReduceSpaces(toLowerCase(equipo));

    cout << "Ingrese el nombre de la competición: ";
    getline(cin >> ws, competicion);
    competicion = trimAndReduceSpaces(toLowerCase(competicion));

    // Buscar la competición de forma manual sin find_if
    auto it = partidosencompeticion.end();
    for (auto itr = partidosencompeticion.begin(); itr != partidosencompeticion.end(); ++itr)
    {
        contadorCondicionales++;
        if (trimAndReduceSpaces(toLowerCase(itr->first)) == competicion)
        {
            contadorCondicionales++;
            it = itr;
            break;
        }
    }

    if (it == partidosencompeticion.end())
    {
        contadorCondicionales++;
        cout << "Competición no encontrada. Las competiciones disponibles son:" << endl;
        for (const auto &entry : partidosencompeticion)
        {
            contadorCondicionales++;
            cout << "- " << entry.first << endl;
        }
        return;
    }

    const vector<Partido> &partidos = it->second;
    bool encontrado = false;

    cout << "Resultados de " << equipo << " en la " << competicion << ":" << endl;

    for (const auto &partido : partidos)
    {
        contadorCondicionales++;
        if (toLowerCase(partido.equipolocal) == equipo || toLowerCase(partido.equipovisitante) == equipo)
        {
            contadorCondicionales++;
            encontrado = true;
            cout << partido.fecha << ": ";
            if (toLowerCase(partido.equipolocal) == equipo)
            {
                contadorCondicionales++;
                cout << partido.goleslocal << " a " << partido.golesvisitante << " ";
                if (partido.goleslocal > partido.golesvisitante)
                {
                    contadorCondicionales++;
                    cout << "ganó a " << partido.equipovisitante << endl;
                }
                else if (partido.goleslocal < partido.golesvisitante)
                {
                    contadorCondicionales++;
                    cout << "perdió con " << partido.equipovisitante << endl;
                }
                else
                {
                    contadorCondicionales++;
                    cout << "empató con " << partido.equipovisitante << endl;
                }
            }
            else
            {
                contadorCondicionales++;
                cout << partido.golesvisitante << " a " << partido.goleslocal << " ";
                if (partido.golesvisitante > partido.goleslocal)
                {
                    contadorCondicionales++;
                    cout << "ganó a " << partido.equipolocal << endl;
                }
                else if (partido.golesvisitante < partido.goleslocal)
                {
                    contadorCondicionales++;
                    cout << "perdió con " << partido.equipolocal << endl;
                }
                else
                {
                    contadorCondicionales++;
                    cout << "empató con " << partido.equipolocal << endl;
                }
            }
        }
    }

    if (!encontrado)
    {
        contadorCondicionales++;
        cout << "No se encontraron partidos para " << equipo << " en la competición " << competicion << "." << endl;
    }
}

// Función para convertir una fecha en formato D/M/YYYY o DD/MM/YYYY a YYYY-MM-DD
string convertirFecha(const string &fecha)
{
    stringstream ss(fecha);
    int dia, mes, anio;
    char sep;

    ss >> dia >> sep >> mes >> sep >> anio;

    stringstream fechaFormateada;
    fechaFormateada << setw(4) << setfill('0') << anio << "-"
                    << setw(2) << setfill('0') << mes << "-"
                    << setw(2) << setfill('0') << dia;

    return fechaFormateada.str(); // Devuelve en formato YYYY-MM-DD para comparación
}

// Función para mostrar resultados de un equipo entre dos fechas
void ResultadosEntreFechas(const map<string, vector<Partido> > &partidosPorCompeticion)
{
    string equipo, fechaInicio, fechaFin;

    cout << "Ingrese el nombre del equipo: ";
    getline(cin >> ws, equipo);
    equipo = trimAndReduceSpaces(toLowerCase(equipo));

    cout << "Ingrese la fecha de inicio (DD-MM-YYYY): ";
    getline(cin, fechaInicio);
    cout << "Ingrese la fecha de fin (DD-MM-YYYY): ";
    getline(cin, fechaFin);

    // Convertimos las fechas de inicio y fin al formato YYYY-MM-DD para comparación
    string fechaInicioComp = convertirFecha(fechaInicio);
    string fechaFinComp = convertirFecha(fechaFin);

    bool encontrado = false;

    cout << "Resultados de " << equipo << " entre " << fechaInicio << " y " << fechaFin << ":" << endl;

    // Recorrer todas las competiciones
    for (const auto &entrada : partidosPorCompeticion)
    {
        contadorCondicionales++;
        const string &competicion = entrada.first;
        const vector<Partido> &partidos = entrada.second;

        // Filtrar los partidos del equipo entre las fechas dadas
        for (const auto &partido : partidos)
        {
            contadorCondicionales++;
            // Convertir la fecha del partido al formato YYYY-MM-DD para comparación
            string fechaPartidoComp = convertirFecha(partido.fecha);

            // Verificar si el partido está dentro del rango de fechas y si corresponde al equipo ingresado
            if (fechaPartidoComp >= fechaInicioComp && fechaPartidoComp <= fechaFinComp &&
                (toLowerCase(partido.equipolocal) == equipo || toLowerCase(partido.equipovisitante) == equipo))
            {
                contadorCondicionales++;

                encontrado = true;
                cout << equipo << " " << partido.fecha << " ";

                if (toLowerCase(partido.equipolocal) == equipo)
                {
                    contadorCondicionales++;
                    cout << partido.goleslocal << " a " << partido.golesvisitante << " ";
                    if (partido.goleslocal > partido.golesvisitante)
                    {
                        contadorCondicionales++;
                        cout << "gano a " << partido.equipovisitante;
                    }
                    else if (partido.goleslocal < partido.golesvisitante)
                    {
                        contadorCondicionales++;
                        cout << "perdio con " << partido.equipovisitante;
                    }
                    else
                    {
                        contadorCondicionales++;
                        cout << "empato con " << partido.equipovisitante;
                    }
                }
                else
                {
                    contadorCondicionales++;
                    cout << partido.golesvisitante << " a " << partido.goleslocal << " ";
                    if (partido.golesvisitante > partido.goleslocal)
                    {
                        contadorCondicionales++;
                        cout << "gano a " << partido.equipolocal;
                    }
                    else if (partido.golesvisitante < partido.goleslocal)
                    {
                        contadorCondicionales++;
                        cout << "perdio con " << partido.equipolocal;
                    }
                    else
                    {
                        contadorCondicionales++;
                        cout << "empato con " << partido.equipolocal;
                    }
                }

                cout << " en " << competicion << endl;
            }
        }
    }

    if (!encontrado)
    {
        contadorCondicionales++;
        cout << "No se encontraron partidos de " << equipo << " entre las fechas especificadas." << endl;
    }
}

/*  Punto c dinamico). Comparar los rendimientos de dos equipos,dicriminadno competicion. */
void CompararRendimientoEquipos(const map<string, vector<Partido> > &PartidosEnCompeticion)
{
    string equipo1, equipo2;
    cout << "Ingrese el nombre del primer equipo: ";
    getline(cin, equipo1);
    cout << "Ingrese el nombre del segundo equipo: ";
    getline(cin, equipo2);

    // Map para almacenar [equipo][competicion] -> pair<goles_favor, goles_contra>
    map<string, map<string, pair<int, int>>> estadisticasEquipos;

    // Calcular estadísticas para ambos equipos
    for (const auto &[competicion, partidos] : PartidosEnCompeticion)
    {
        contadorCondicionales++;
        for (const auto &partido : partidos)
        {
            contadorCondicionales++;
            // Procesar equipo local
            if (partido.equipolocal == equipo1 || partido.equipolocal == equipo2)
            {
                contadorCondicionales++;
                estadisticasEquipos[partido.equipolocal][competicion].first += partido.goleslocal;
                estadisticasEquipos[partido.equipolocal][competicion].second += partido.golesvisitante;
            }
            // Procesar equipo visitante
            if (partido.equipovisitante == equipo1 || partido.equipovisitante == equipo2)
            {
                contadorCondicionales++;
                estadisticasEquipos[partido.equipovisitante][competicion].first += partido.golesvisitante;
                estadisticasEquipos[partido.equipovisitante][competicion].second += partido.goleslocal;
            }
        }
    }

    // Mostrar resultados
    for (const auto &[equipo, competiciones] : estadisticasEquipos)
    {
        contadorCondicionales++;
        for (const auto &[competicion, stats] : competiciones)
        {
            contadorCondicionales++;
            cout << "-" << equipo
                 << " Goles a favor: " << stats.first
                 << " Goles en contra: " << stats.second
                 << " en " << competicion << "." << endl;
        }
    }
}

void CompararRendimientoParticular(const map<string, vector<Partido> > &PartidosEnCompeticion)
{
    string equipo1, equipo2;
    cout << "Ingrese el nombre del primer equipo: ";
    getline(cin, equipo1);
    cout << "Ingrese el nombre del segundo equipo: ";
    getline(cin, equipo2);

    int partidosTotales = 0;
    int empates = 0;
    int victorias1 = 0;
    int victorias2 = 0;

    // Debug: Imprimir los equipos que estamos buscando
    cout << "Buscando partidos entre: " << equipo1 << " y " << equipo2 << endl;

    // Buscar enfrentamientos directos
    for (const auto &[competicion, partidos] : PartidosEnCompeticion)
    {
        contadorCondicionales++;
        for (const auto &partido : partidos)
        {
            contadorCondicionales++;

            if ((partido.equipolocal == equipo1 && partido.equipovisitante == equipo2) ||
                (partido.equipolocal == equipo2 && partido.equipovisitante == equipo1))
            {
                contadorCondicionales++;

                partidosTotales++;

                if (partido.goleslocal == partido.golesvisitante)
                {
                    contadorCondicionales++;
                    empates++;
                }
                else
                {
                    contadorCondicionales++;
                    // Si equipo1 es local
                    if (partido.equipolocal == equipo1)
                    {
                        contadorCondicionales++;
                        if (partido.goleslocal > partido.golesvisitante)
                            victorias1++;
                        else
                            victorias2++;
                    }
                    // Si equipo1 es visitante
                    else
                    {
                        contadorCondicionales++;
                        if (partido.golesvisitante > partido.goleslocal)
                            victorias1++;
                        else
                            victorias2++;
                    }
                }
            }
        }
    }

    // Mostrar resultados
    cout << "-Cantidad de partidos jugados entre ellos: " << partidosTotales << endl;
    cout << "-Cantidad de empates: " << empates << endl;

    if (victorias1 == victorias2)
    {
        contadorCondicionales++;
        cout << "-Ambos equipos tienen la misma cantidad de victorias: "
             << victorias1 << " cada uno" << endl;
    }
    else
    {
        contadorCondicionales++;
        string equipoGanador = (victorias1 > victorias2) ? equipo1 : equipo2;
        cout << "-Equipo que mas partidos dados entre los dos gano: " << equipoGanador << endl;
        cout << "(" << equipo1 << ": " << victorias1 << " victorias, "
             << equipo2 << ": " << victorias2 << " victorias)" << endl;
    }
}

void FiltrarEquiposPorPromedioGoles(const map<string, vector<Partido> > &PartidosEnCompeticion)
{
    double umbral;
    char opcion;

    cout << "Ingrese el umbral de goles promedio por partido: ";
    cin >> umbral;
    cin.ignore();

    cout << "Desea ver equipos por encima (A) o por debajo (B) del umbral? [A/B]: ";
    cin >> opcion;
    cin.ignore();

    // Map para almacenar [competicion][equipo] -> {goles totales, partidos jugados}
    map<string, map<string, pair<int, int>>> estadisticasEquipos;

    // Recolectar datos
    for (const auto &[competicion, partidos] : PartidosEnCompeticion)
    {
        contadorCondicionales++;
        for (const auto &partido : partidos)
        {
            contadorCondicionales++;
            // Contabilizar goles del equipo local
            estadisticasEquipos[competicion][partido.equipolocal].first += partido.goleslocal;
            estadisticasEquipos[competicion][partido.equipolocal].second++;

            // Contabilizar goles del equipo visitante
            estadisticasEquipos[competicion][partido.equipovisitante].first += partido.golesvisitante;
            estadisticasEquipos[competicion][partido.equipovisitante].second++;
        }
    }

    // Mostrar resultados
    cout << "\nEquipos ";
    if (opcion == 'A' || opcion == 'a')
    {
        contadorCondicionales++;
        cout << "por encima";
    }
    else
    {
        contadorCondicionales++;
        cout << "por debajo";
    }
    cout << " del umbral de " << umbral << " goles promedio:\n"
         << endl;

    // Procesar y mostrar resultados por competición
    for (const auto &[competicion, equipos] : estadisticasEquipos)
    {
        contadorCondicionales++;
        bool hayEquiposEnCompeticion = false;

        for (const auto &[equipo, stats] : equipos)
        {
            contadorCondicionales++;
            double promedio = static_cast<double>(stats.first) / stats.second;

            bool cumpleCondicion = (opcion == 'A' || opcion == 'a') ? (promedio >= umbral) : (promedio <= umbral);

            if (cumpleCondicion)
            {
                contadorCondicionales++;
                if (!hayEquiposEnCompeticion)
                {
                    contadorCondicionales++;
                    cout << "\nCompeticion: " << competicion << endl;
                    hayEquiposEnCompeticion = true;
                }
                cout << "- " << equipo << ": "
                     << fixed << setprecision(2) << promedio
                     << " goles promedio por partido" << endl;
            }
        }
    }
}

void ModificarDatosMenu(map<string, vector<Partido> > &PartidosEnCompeticion)
{
    int opcion;
    do
    {
        cout << "----- Modificación de Datos -----" << endl;
        cout << "1. Agregar un partido" << endl;
        cout << "2. Eliminar un partido" << endl;
        cout << "3. Modificar un partido" << endl;
        cout << "4. Volver al menú principal" << endl;
        cout << "Elige una opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion)
        {
        case 1:
            AgregarPartido(PartidosEnCompeticion);
            break;
        case 2:
            EliminarPartido(PartidosEnCompeticion);
            break;
        case 3:
            ModificarPartido(PartidosEnCompeticion);
            break;
        case 4:
            cout << "Volviendo al menú principal..." << endl;
            return;
        default:
            cout << "Opción no válida, intenta de nuevo." << endl;
        }
    } while (opcion != 4);
}


