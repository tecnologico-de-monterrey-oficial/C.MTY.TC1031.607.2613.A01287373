
//carolina vildósola guzmán a01287373

#ifndef Registro_h
#define Registro_h

#include <iostream>
#include <string>
#include <sstream>
#include <cstdint>

using namespace std;

struct Registro {
    string month;
    int day;
    int year;
    string time;
    string ip;
    string message;

    uint32_t ipNumber;

    bool validate(string& reason);
    bool operator<(const Registro& other) const;
    bool operator>(const Registro& other) const;
    string toString() const;
};

// Convertimos el mes a un numero
inline int monthNumber(string month) {
    string months[] = {
        "Jan", "Feb", "Mar", "Apr",
        "May", "Jun", "Jul", "Aug",
        "Sep", "Oct", "Nov", "Dec"
    };

    for (int i = 0; i < 12; i++) {
        if (month == months[i]) {
            return i + 1;
        }
    }

    return 0;
}

// Validamos la fecha
inline bool validDate(string month, int day, int year) {
    int m = monthNumber(month);

    if (m == 0 || year < 1 || day < 1) {
        return false;
    }

    int days[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    // Revisamos si el año es bisiesto
    if (year % 400 == 0 ||
        (year % 4 == 0 && year % 100 != 0)) {
        days[1] = 29;
    }

    return day <= days[m - 1];
}

// Validamos la hora
inline bool validTime(string time) {
    if (time.size() != 8) {
        return false;
    }

    if (time[2] != ':' || time[5] != ':') {
        return false;
    }

    for (int i = 0; i < 8; i++) {
        if (i != 2 && i != 5) {
            if (time[i] < '0' || time[i] > '9') {
                return false;
            }
        }
    }

    int hour = stoi(time.substr(0, 2));
    int minute = stoi(time.substr(3, 2));
    int second = stoi(time.substr(6, 2));

    return hour < 24 && minute < 60 && second < 60;
}

// Validamos la IP y la convertimos a numero
inline bool validIP(string ip, uint32_t& number) {
    number = 0;

    int value = 0;
    int digits = 0;
    int parts = 0;

    for (int i = 0; i < ip.size(); i++) {
        char c = ip[i];

        if (c >= '0' && c <= '9') {
            value = value * 10 + (c - '0');
            digits++;

            if (value > 255 || digits > 3) {
                return false;
            }
        } else if (c == '.') {
            if (digits == 0 || parts >= 3) {
                return false;
            }

            number = number * 256 + value;
            parts++;

            value = 0;
            digits = 0;
        } else {
            return false;
        }
    }

    // Validamos la ultima parte de la IP
    if (parts != 3 || digits == 0) {
        return false;
    }

    number = number * 256 + value;

    return true;
}

// Validamos todos los datos del registro
inline bool Registro::validate(string& reason) {
    reason = "";

    if (!validDate(month, day, year)) {
        reason = "Fecha invalida";
        return false;
    }

    if (!validTime(time)) {
        reason = "Hora invalida";
        return false;
    }

    if (!validIP(ip, ipNumber)) {
        reason = "IP invalida";
        return false;
    }

    if (message.find_first_not_of(" \t\r\n") == string::npos) {
        reason = "Mensaje vacio";
        return false;
    }

    return true;
}

// Comparamos dos registros
inline bool Registro::operator<(const Registro& other) const {

    // Primero comparamos la IP
    if (ipNumber != other.ipNumber) {
        return ipNumber < other.ipNumber;
    }

    // Si tienen la misma IP comparamos la fecha
    if (year != other.year) {
        return year < other.year;
    }

    if (month != other.month) {
        return monthNumber(month) < monthNumber(other.month);
    }

    if (day != other.day) {
        return day < other.day;
    }

    // Comparamos la hora
    if (time != other.time) {
        return time < other.time;
    }

    // Por ultimo comparamos el mensaje
    return message < other.message;
}

inline bool Registro::operator>(const Registro& other) const {
    return other < *this;
}

// Formato para los archivos de salida
inline string Registro::toString() const {
    return month + " " +
           to_string(day) + " " +
           to_string(year) + " " +
           time + " " +
           ip + " " +
           message;
}

#endif
