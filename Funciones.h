#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <map>
#include <ctime>
#include <cctype>
#include <iomanip>
#include <limits>
#include "Cola/ColaPrioridad.h"

using namespace std;

struct Partido
{
    string jornada;
    string fecha;
    string equipolocal;
    string equipovisitante;
    string competicion;
    int goleslocal;
    int golesvisitante;
    int golestotal;
};

struct Estadisticas
{
    int triunfos = 0;
    int derrotas = 0;
};

struct EquipoGoles {
    string equipo;
    int goles;
    string competicion;

    // Constructor por defecto necesario para la cola de prioridad
    EquipoGoles() : equipo(""), goles(0), competicion("") {}

    // Constructor con parámetros
    EquipoGoles(string e, int g, string c) : equipo(e), goles(g), competicion(c) {}
};

extern unsigned long long contadorCondicionales;

void Guardardatos(map<string, vector<Partido> > &PartidosEnCompeticion);
bool Compararpartidos(const Partido &a, const Partido &b);
void Obtener5partidos(const map<string, vector<Partido> > &PartidosEnCompeticion);
void Mostrargolestotalesequipo(const map<string, vector<Partido> > &PartidosEnCompeticion);
void Mostrarpromediogolesequipos(const map<string, vector<Partido> > &PartidosEnCompeticion);
void Totalderrytriun(const map<string, vector<Partido> > &PartidosEnCompeticion);
void Fechamasymenosgoles(const map<string, vector<Partido> > &PartidosEnCompeticion);
void CompeticionMasgolesconvertidos(const map<string, vector<Partido> > &PartidosEnCompeticion);
void equipoConMasYMenosGoles(const map<string, vector<Partido> > &partidosPorCompeticion);
void AgregarPartido(map<string, vector<Partido> > &PartidosEnCompeticion);
void EliminarPartido(map<string, vector<Partido> > &PartidosEnCompeticion);
void ModificarPartido(map<string, vector<Partido> > &PartidosEnCompeticion);
string toLowerCase(const string &str);
string trimAndReduceSpaces(const string &str);
void ResultadosEquipoCompeticion(const map<string, vector<Partido> > &partidosencompeticion);
string convertirFecha(const string &fecha);
void ResultadosEntreFechas(const map<string, vector<Partido> > &partidosPorCompeticion);
void CompararRendimientoEquipos(const map<string, vector<Partido> > &PartidosEnCompeticion);
void CompararRendimientoParticular(const map<string, vector<Partido> > &PartidosEnCompeticion);
void FiltrarEquiposPorPromedioGoles(const map<string, vector<Partido> > &PartidosEnCompeticion);
void ModificarDatosMenu(map<string, vector<Partido> > &PartidosEnCompeticion);

#endif
