

// Caro Vildosola a01287373
#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cctype>
#include <climits>

using namespace std;

// datos de cada ruta
struct Ruta {
    string origin;
    string destination;
    int trainTime;
    int trainDistance;
    int carTime;
    int carDistance;
};

// quita espacios al inicio y al final
inline string trim(string text) {
    int start = 0;
    int end = (int)text.size() - 1;

    while (start <= end && isspace((unsigned char)text[start])) {
        start++;
    }

    while (end >= start && isspace((unsigned char)text[end])) {
        end--;
    }

    return text.substr(start, end - start + 1);
}

// cambia todas las apariciones de un texto
inline void replaceText(string &text, string oldText, string newText) {
    size_t pos = text.find(oldText);

    while (pos != string::npos) {
        text.replace(pos, oldText.size(), newText);
        pos = text.find(oldText, pos + newText.size());
    }
}

// quita acentos y convierte a minusculas
inline string normalize(string name) {
    name = trim(name);

    vector<string> accents = {
        "á", "à", "ä", "â", "ã", "å",
        "Á", "À", "Ä", "Â", "Ã", "Å",
        "é", "è", "ë", "ê",
        "É", "È", "Ë", "Ê",
        "í", "ì", "ï", "î",
        "Í", "Ì", "Ï", "Î",
        "ó", "ò", "ö", "ô", "õ", "ø",
        "Ó", "Ò", "Ö", "Ô", "Õ", "Ø",
        "ú", "ù", "ü", "û",
        "Ú", "Ù", "Ü", "Û",
        "ñ", "Ñ", "ç", "Ç",
        "ý", "Ý", "ÿ", "Ÿ",
        "š", "Š", "ž", "Ž",
        "č", "Č", "ć", "Ć",
        "ł", "Ł", "ń", "Ń",
        "ř", "Ř", "ě", "Ě",
        "ą", "Ą", "ę", "Ę",
        "ś", "Ś", "ź", "Ź", "ż", "Ż",
        "ă", "Ă", "ș", "Ș", "ş", "Ş",
        "ț", "Ț", "ţ", "Ţ",
        "ğ", "Ğ", "ı", "İ",
        "đ", "Đ", "ů", "Ů",
        "ď", "Ď", "ť", "Ť",
        "ľ", "Ľ", "ĺ", "Ĺ",
        "ŕ", "Ŕ", "ő", "Ő", "ű", "Ű"
    };

    vector<string> letters = {
        "a", "a", "a", "a", "a", "a",
        "a", "a", "a", "a", "a", "a",
        "e", "e", "e", "e",
        "e", "e", "e", "e",
        "i", "i", "i", "i",
        "i", "i", "i", "i",
        "o", "o", "o", "o", "o", "o",
        "o", "o", "o", "o", "o", "o",
        "u", "u", "u", "u",
        "u", "u", "u", "u",
        "n", "n", "c", "c",
        "y", "y", "y", "y",
        "s", "s", "z", "z",
        "c", "c", "c", "c",
        "l", "l", "n", "n",
        "r", "r", "e", "e",
        "a", "a", "e", "e",
        "s", "s", "z", "z", "z", "z",
        "a", "a", "s", "s", "s", "s",
        "t", "t", "t", "t",
        "g", "g", "i", "i",
        "d", "d", "u", "u",
        "d", "d", "t", "t",
        "l", "l", "l", "l",
        "r", "r", "o", "o", "u", "u"
    };

    for (int i = 0; i < accents.size(); i++) {
        replaceText(name, accents[i], letters[i]);
    }

    for (int i = 0; i < name.size(); i++) {
        name[i] = tolower((unsigned char)name[i]);
    }

    return name;
}

// separa los campos del csv
inline vector<string> splitCSV(string line) {
    vector<string> fields;
    string field;
    bool quotes = false;

    for (int i = 0; i < line.size(); i++) {
        char c = line[i];

        if (c == '"') {
            if (quotes && i + 1 < line.size() && line[i + 1] == '"') {
                field += '"';
                i++;
            } else {
                quotes = !quotes;
            }
        } else if (c == ',' && !quotes) {
            fields.push_back(trim(field));
            field = "";
        } else {
            field += c;
        }
    }

    if (quotes) {
        return vector<string>();
    }

    fields.push_back(trim(field));

    return fields;
}

// revisa que el texto solo tenga numeros
inline bool isNumber(string text) {
    if (text.empty()) {
        return false;
    }

    for (int i = 0; i < text.size(); i++) {
        if (!isdigit((unsigned char)text[i])) {
            return false;
        }
    }

    return true;
}

// convierte un texto a entero sin pasarse del limite
inline bool readNumber(string text, int &number) {
    if (!isNumber(text)) {
        return false;
    }

    number = 0;

    for (int i = 0; i < text.size(); i++) {
        int digit = text[i] - '0';

        if (number > (INT_MAX - digit) / 10) {
            return false;
        }

        number = number * 10 + digit;
    }

    return true;
}

// valida una distancia
inline bool validDistance(string text, int &distance) {
    return readNumber(text, distance) && distance > 0;
}

// convierte las horas a minutos
inline bool validTime(string text, int &minutes) {
    size_t pos = text.find(':');

    if (pos == string::npos) {
        return false;
    }

    string hoursText = text.substr(0, pos);
    string minutesText = text.substr(pos + 1);

    int hours;
    int mins;

    if (minutesText.size() != 2) {
        return false;
    }

    if (!readNumber(hoursText, hours) ||
        !readNumber(minutesText, mins)) {
        return false;
    }

    if (mins > 59) {
        return false;
    }

    if (hours > (INT_MAX - mins) / 60) {
        return false;
    }

    minutes = hours * 60 + mins;

    return true;
}

// revisa los datos de un medio de transporte
inline bool validTransport(string timeText, string distanceText,
                           int &time, int &distance) {

    // si no existe el medio usamos -1
    if (timeText.empty() && distanceText.empty()) {
        time = -1;
        distance = -1;
        return true;
    }

    if (timeText.empty() || distanceText.empty()) {
        return false;
    }

    return validTime(timeText, time) &&
           validDistance(distanceText, distance);
}

// revisa que el renglon sea válido
inline bool validateRoute(vector<string> fields, Ruta &route,
                          string &error) {

    if (fields.size() != 6) {
        error = "no tiene 6 campos";
        return false;
    }

    route.origin = fields[0];
    route.destination = fields[1];

    if (route.origin.empty() || route.destination.empty()) {
        error = "ciudad vacia";
        return false;
    }

    if (normalize(route.origin) == normalize(route.destination)) {
        error = "origen y destino son iguales";
        return false;
    }

    if (!validTransport(fields[2], fields[3],
                        route.trainTime, route.trainDistance)) {
        error = "datos de tren invalidos";
        return false;
    }

    if (!validTransport(fields[4], fields[5],
                        route.carTime, route.carDistance)) {
        error = "datos de carro invalidos";
        return false;
    }

    if (route.trainTime == -1 && route.carTime == -1) {
        error = "no hay conexion por ningun medio";
        return false;
    }

    return true;
}

// revisa si ya existe la conexión
inline bool isDuplicate(const vector<Ruta> &routes, const Ruta &route) {
    string origin = normalize(route.origin);
    string destination = normalize(route.destination);

    for (int i = 0; i < routes.size(); i++) {
        if (normalize(routes[i].origin) == origin &&
            normalize(routes[i].destination) == destination) {
            return true;
        }
    }

    return false;
}

// regresa los minutos al formato h:mm
inline string formatTime(long long minutes) {
    if (minutes < 0) {
        return "-";
    }

    stringstream result;

    result << minutes / 60 << ":"
           << setw(2) << setfill('0') << minutes % 60;

    return result.str();
}

// formato para la lista de adyacencias
inline string formatTransport(int time, int distance) {
    if (time == -1 || distance == -1) {
        return "-";
    }

    return formatTime(time) + " " + to_string(distance) + " km";
}

#endif
