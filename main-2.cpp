/*
  ============================================================
  Proyecto: Actividad Integral 1 - El ataque de las botnets
  Descripción:
  Programa que lee una bitácora CSV con eventos de red,
  ordena los registros cronológicamente por fecha y hora,
  los almacena en un nuevo archivo con el mismo formato
  y despliega todos los eventos a partir de una fecha
  ingresada por el usuario.
  
  Autor: Valeria Portilla Robles (A01752371),
          Alexa Ávila Luna (A01803526),
          Diego Sánchez Mancilla (A01802999)

  Fecha: 06/10/2025
  ============================================================
*/

#include <iostream>
#include <ctime>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>

using std::cin;
using std::cout;
using std::string;
using std::vector;

/* ============================================================
   ESTRUCTURAS DE DATOS
   ============================================================ */

// Estructura Ip
// Propósito: Representar una dirección IP separada en sus 4 octetos.
struct Ip {
    int o1, o2, o3, o4;
};

// Estructura Event
// Propósito: Representar un registro completo de la bitácora de red,
// incluyendo fecha, hora, IPs, puertos y dominios.
struct Event {
    std::tm ts{};        // Fecha y hora
    Ip ipO{};            // IP origen
    string portO;        // Puerto origen
    string domainO;      // Dominio origen
    Ip ipD{};            // IP destino
    string portD;        // Puerto destino
    string domainD;      // Dominio destino
};

/* ============================================================
   SOBRECARGAS DE OPERADORES
   ============================================================ */

// operator<< para Ip
// Propósito: Mostrar la IP en formato "a.b.c.d" o "-" si no aplica.
std::ostream& operator<<(std::ostream &os, const Ip &i) {
    if (i.o1 == 0) os << "-";
    else os << i.o1 << "." << i.o2 << "." << i.o3 << "." << i.o4;
    return os;
}

// operator<< para Event
// Propósito: Mostrar un evento completo en formato CSV.
std::ostream& operator<<(std::ostream &os, const Event &e) {
    char dateOutput[20];
    strftime(dateOutput, 20, "%d-%m-%Y,%T", &e.ts);
    os << dateOutput << "," << e.ipO << "," << e.portO << ","
       << e.domainO << "," << e.ipD << "," << e.portD << ","
       << e.domainD;
    return os;
}

/* ============================================================
   FUNCIONES AUXILIARES
   ============================================================ */

// compareTm
// Propósito: Comparar dos estructuras std::tm (fecha y hora).
// Parámetros: a, b -> estructuras de tiempo a comparar.
// Retorno: -1 si a < b, 1 si a > b, 0 si son iguales.
static inline int compareTm(const std::tm &a, const std::tm &b) {
    if (a.tm_year != b.tm_year) return (a.tm_year < b.tm_year) ? -1 : 1;
    if (a.tm_mon  != b.tm_mon ) return (a.tm_mon  < b.tm_mon ) ? -1 : 1;
    if (a.tm_mday != b.tm_mday) return (a.tm_mday < b.tm_mday) ? -1 : 1;
    if (a.tm_hour != b.tm_hour) return (a.tm_hour < b.tm_hour) ? -1 : 1;
    if (a.tm_min  != b.tm_min ) return (a.tm_min  < b.tm_min ) ? -1 : 1;
    if (a.tm_sec  != b.tm_sec ) return (a.tm_sec  < b.tm_sec ) ? -1 : 1;
    return 0;
}

// Sobrecarga de operador <
// Propósito: Permitir que std::sort ordene eventos por fecha y hora.
bool operator<(const Event &e1, const Event &e2) {
    return compareTm(e1.ts, e2.ts) < 0;
}

// parseIp
// Propósito: Convertir una cadena con formato "a.b.c.d" o "-" a una estructura Ip.
// Parámetros: s -> cadena con la IP.
// Retorno: Ip con valores numéricos o 0.0.0.0 si es "-".
static inline Ip parseIp(const string &s) {
    if (s == "-") return {0,0,0,0};
    Ip out{};
    char dot;
    std::istringstream ss(s);
    ss >> out.o1 >> dot >> out.o2 >> dot >> out.o3 >> dot >> out.o4;
    return out;
}

// parseDateTime
// Propósito: Convertir fecha y hora en texto a estructura std::tm.
// Parámetros: date_ddmmyyyy -> "dd-mm-YYYY", time_hhmmss -> "hh:mm:ss".
// Retorno: std::tm con los componentes asignados.
static inline std::tm parseDateTime(const string &date_ddmmyyyy,
                                    const string &time_hhmmss) {
    std::tm t{};
    char dash;
    int d, m, y;
    std::istringstream ds(date_ddmmyyyy);
    ds >> d >> dash >> m >> dash >> y;
    int hh, mm, ss;
    char colon;
    std::istringstream ts(time_hhmmss);
    ts >> hh >> colon >> mm >> colon >> ss;

    t.tm_year = y - 1900;
    t.tm_mon  = m - 1;
    t.tm_mday = d;
    t.tm_hour = hh;
    t.tm_min  = mm;
    t.tm_sec  = ss;
    return t;
}

// parseEventCsvLine
// Propósito: Leer una línea del CSV y convertirla en un objeto Event.
// Parámetros: line -> texto CSV, e -> referencia a Event donde se guardan los datos.
// Retorno: true si se pudo parsear correctamente.
static inline bool parseEventCsvLine(const string &line, Event &e) {
    std::istringstream ss(line);
    string dateS, timeS, ipOS, portOS, domOS, ipDS, portDS, domDS;

    if (!std::getline(ss, dateS, ',')) return false;
    if (!std::getline(ss, timeS, ',')) return false;
    if (!std::getline(ss, ipOS, ',')) return false;
    if (!std::getline(ss, portOS, ',')) return false;
    if (!std::getline(ss, domOS, ',')) return false;
    if (!std::getline(ss, ipDS, ',')) return false;
    if (!std::getline(ss, portDS, ',')) return false;
    if (!std::getline(ss, domDS))      return false;

    e.ts       = parseDateTime(dateS, timeS);
    e.ipO      = parseIp(ipOS);
    e.portO    = portOS;
    e.domainO  = domOS;
    e.ipD      = parseIp(ipDS);
    e.portD    = portDS;
    e.domainD  = domDS;
    return true;
}

/* ============================================================
   FUNCIÓN PRINCIPAL
   ============================================================ */

int main() {
    const string inputFile  = "equipo4.csv";          // Archivo original
    const string outputFile = "equipo4_sorted.csv";   // Archivo ordenado

    // 1) Leer archivo CSV
    std::ifstream fin(inputFile);
    if (!fin) {
        std::cerr << "Error: No se pudo abrir " << inputFile << "\n";
        return 1;
    }

    vector<Event> logs;
    string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;
        Event e{};
        if (parseEventCsvLine(line, e)) logs.push_back(e);
    }
    fin.close();

    // 2) Ordenar eventos cronológicamente
    std::sort(logs.begin(), logs.end());

    // 3) Guardar archivo ordenado
    std::ofstream fout(outputFile);
    if (!fout) {
        std::cerr << "Error: No se pudo crear " << outputFile << "\n";
        return 1;
    }
    for (const auto &e : logs) fout << e << "\n";
    fout.close();
    cout << "Archivo ordenado escrito en: " << outputFile << "\n";

    // 4) Solicitar fecha y mostrar eventos a partir de ella
    int d, m, y;
    cout << "Ingresa una fecha (DD MM AAAA): ";
    cin >> d >> m >> y;

    std::tm from{};
    from.tm_year = y - 1900;
    from.tm_mon  = m - 1;
    from.tm_mday = d;
    from.tm_hour = 0;
    from.tm_min  = 0;
    from.tm_sec  = 0;

    // 5) Buscar primera coincidencia (find_if con lambda)
    auto startsOnOrAfter = [from](const Event &e) {
        return compareTm(e.ts, from) >= 0;
    };

    auto it = std::find_if(logs.begin(), logs.end(), startsOnOrAfter);
    if (it == logs.end()) {
        cout << "No hay eventos a partir de esa fecha.\n";
        return 0;
    }

    // 6) Imprimir eventos desde la fecha seleccionada
    cout << "\nEventos a partir de la fecha ingresada:\n";
    for (; it != logs.end(); ++it) cout << *it << "\n";

    return 0;
}
