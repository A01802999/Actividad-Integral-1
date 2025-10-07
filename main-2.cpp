/*
  ============================================================
  Proyecto: Actividad Integral 1 - El ataque de las botnets
  Descripción:
  Programa que lee una bitácora CSV con eventos de red,
  ordena los registros cronológicamente por fecha y hora,
  los almacena en un nuevo archivo con el mismo formato
  y despliega todos los eventos a partir de una fecha
  ingresada por el usuario.
  
  Autor: Valeria Portilla Robles A01752371, Alexa Ávila Luna A01803526, Diego Sánchez Mancilla A01802999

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

// ---------- Estructuras dadas ----------
struct ip {
    int o1, o2, o3, o4;         //Guarda IP
};

struct event {
    std::tm ts{};     // fecha-hora
    ip ip_o{};        // IP origen
    string port_o;    // puerto origen
    string domain_o;  // dominio origen
    ip ip_d{};        // IP destino
    string port_d;    // puerto destino
    string domain_d;  // dominio destino
};

// ---------- Sobrecarga para imprimir  ----------
std::ostream& operator<<(std::ostream &os, const ip &i) {
    if (i.o1 == 0) os << "-";   // IP no conocida
    else os << i.o1 << "." << i.o2 << "." << i.o3 << "." << i.o4;
    return os;
}
std::ostream& operator<<(std::ostream &os, const event &e) {
    char date_output[20];
    //Convierte la fecha y hora a string con formato dd-mm-YYYY,HH:MM:SS
    strftime(date_output, 20, "%d-%m-%Y,%T", &e.ts);
    os << date_output << "," << e.ip_o << "," << e.port_o << ","
       << e.domain_o << "," << e.ip_d << "," << e.port_d << ","
       << e.domain_d;
    return os;
}

// ---------- comparación por fecha-hora ----------
static inline int cmp_tm(const std::tm &a, const std::tm &b) {
    if (a.tm_year != b.tm_year) return (a.tm_year < b.tm_year) ? -1 : 1;
    if (a.tm_mon  != b.tm_mon ) return (a.tm_mon  < b.tm_mon ) ? -1 : 1;
    if (a.tm_mday != b.tm_mday) return (a.tm_mday < b.tm_mday) ? -1 : 1;
    if (a.tm_hour != b.tm_hour) return (a.tm_hour < b.tm_hour) ? -1 : 1;
    if (a.tm_min  != b.tm_min ) return (a.tm_min  < b.tm_min ) ? -1 : 1;
    if (a.tm_sec  != b.tm_sec ) return (a.tm_sec  < b.tm_sec ) ? -1 : 1;
    return 0;   // iguales
}
// sort (libreria) se ocupa para ordenar por su fecha 
bool operator<(const event &e1, const event &e2) {
    return cmp_tm(e1.ts, e2.ts) < 0;
}

// ---------- Convierte una cadena en IP ----------
static inline ip parse_ip(const string &s) {
    if (s == "-") return {0,0,0,0};
    ip out{};
    char dot;
    std::istringstream ss(s);
    ss >> out.o1 >> dot >> out.o2 >> dot >> out.o3 >> dot >> out.o4;
    return out;
}
//---------Convierte fecha y hora en componentes individuales (struct tm) ----------
static inline std::tm parse_date_time(const string &date_ddmmyyyy,
                                      const string &time_hhmmss) {
    std::tm t{};
    char dash;
    int d, m, y;

    //Lee la fecha en formato dd-mm-YYYY
    std::istringstream ds(date_ddmmyyyy);
    ds >> d >> dash >> m >> dash >> y;
    int hh, mm, ss;
    char colon;

    //Lee la hora en formato HH:MM:SS
    std::istringstream ts(time_hhmmss);
    ts >> hh >> colon >> mm >> colon >> ss;

    // Ajusta a formato de struct tm
    t.tm_year = y - 1900; 
    t.tm_mon  = m - 1;    
    t.tm_mday = d;        
    t.tm_hour = hh;
    t.tm_min  = mm;
    t.tm_sec  = ss;
    return t; 
}

// Lee una línea del CSV  y regresa event
static inline bool parse_event_csv_line(const string &line, event &e) {

    // Formato: dd-mm-YYYY,HH:MM:SS,ip_o,port_o,dom_o,ip_d,port_d,dom_d
    std::istringstream ss(line);
    string date_s, time_s, ip_o_s, port_o_s, dom_o_s, ip_d_s, port_d_s, dom_d_s;

    // Extrae los campos separados por comas
    if (!std::getline(ss, date_s, ',')) return false;
    if (!std::getline(ss, time_s, ',')) return false;
    if (!std::getline(ss, ip_o_s, ',')) return false;
    if (!std::getline(ss, port_o_s, ',')) return false;
    if (!std::getline(ss, dom_o_s, ',')) return false;
    if (!std::getline(ss, ip_d_s, ',')) return false;
    if (!std::getline(ss, port_d_s, ',')) return false;
    if (!std::getline(ss, dom_d_s))      return false;

    // Convierte y asigna a event
    e.ts       = parse_date_time(date_s, time_s);
    e.ip_o     = parse_ip(ip_o_s);
    e.port_o   = port_o_s;
    e.domain_o = dom_o_s;
    e.ip_d     = parse_ip(ip_d_s);
    e.port_d   = port_d_s;
    e.domain_d = dom_d_s;
    return true;
}

// ---------- main ----------
int main() {
    // Leer CSV y guardar en vector<event>
    const string input_file  = "equipo4.csv";          // Nombre del archivo de entrada
    const string output_file = "equipo4_sorted.csv";   // Nombre del archivo ordenado de salida

    // Abrir archivo de entrada
    std::ifstream fin(input_file);
    if (!fin) {
        std::cerr << "No pude abrir " << input_file << "\n";
        return 1;   //Termina si no existe el archivo
    }

    // Leer línea por línea y convertir a event (guarda)
    vector<event> logs;
    string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue; // Ignora líneas vacías
        event e{};
        if (parse_event_csv_line(line, e)) {
            logs.push_back(e);  // Agrega evento al vector
        }
    }
    fin.close();       // Cierra archivo de entrada

    // Ordenar los eventos cronológicamente
    std::sort(logs.begin(), logs.end());

    // Guarda el archivo ordenado
    std::ofstream fout(output_file);
    if (!fout) {
        std::cerr << "No pude crear " << output_file << "\n";
        return 1;
    }
    for (const auto &e : logs) {
        fout << e << "\n";  //Escribe cada evento en formato CSV
    }
    fout.close();
    cout << "Archivo ordenado escrito en: " << output_file << "\n";

    // Solicitar fecha y desplegar desde esa fecha
    int d, m, y;
    cout << "Ingresa una fecha (DD MM AAAA): ";
    cin >> d >> m >> y;

    //Crear fecha a partir de la entrada del usuario
    std::tm from{};
    from.tm_year = y - 1900;
    from.tm_mon  = m - 1;
    from.tm_mday = d;
    from.tm_hour = 0;  // desde las 00:00:00
    from.tm_min  = 0;
    from.tm_sec  = 0;

    // Buscar el primer evento que ocurra en esa fecha o después
    auto starts_on_or_after = [from](const event &e) {
        return cmp_tm(e.ts, from) >= 0;
    };

    //Encontrar primera ocurrencia y mostrar el resto
    auto it = std::find_if(logs.begin(), logs.end(), starts_on_or_after);
    if (it == logs.end()) {
        cout << "No hay eventos a partir de esa fecha.\n";
        return 0;
    }

    // Imprime desde la fecha dada en adelante
    for (; it != logs.end(); ++it) {
        cout << *it << "\n";
    }
    return 0;
}
