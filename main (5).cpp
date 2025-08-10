#include<iostream>
#include<string>
using namespace std;

// Funcion para convertir a mayusculas
string convertirAMayusculas(string texto) {
    for(char &c : texto) {
        c = toupper(c);
    }
    return texto;
}

// Funcion para verificar palabaras ofensivas
bool esPalabraOfensiva(string rfc) {
    //Lista de palabras ofensivas
    string palabrasOfensivas[] = {"BUEI", "BUEY", "CACA", "CAGA","CAGO","CULO",
    "COJE", "PEDO", "PENE", "PUTA", "PUTO"};
    
    int cantidadPalabras = sizeof(palabrasOfensivas)/sizeof(palabrasOfensivas[0]);
    
    // Verificar si las primeras 4 letras del RFC estan en la Lista
    string primeras4 = rfc. substr(0, 4);

    for(int i = 0; i < cantidadPalabras; i++) {
        if(primeras4 == palabrasOfensivas[i]) {
            return true;
        }
    }

    return false;
}

int main() {
    string paterno, materno, nombre;
    int dia, mes, anio;
    
    cout << "GENERADOR DE RFC SIMPLE\n";
    cout << "=======================\n\n";
    
    // Pedir datos al usuario
    cout << "Apellido paterno: ";
    getline(cin, paterno);
    paterno = convertirAMayusculas(paterno);
    
    cout << "Apellido materno (si no tiene, escriba X): ";
    getline(cin, materno);
    materno = convertirAMayusculas(materno);
    if(materno.empty()) materno = "X";
    
    cout << "Nombre(S): ";
    getline(cin, nombre);
    nombre = convertirAMayusculas(nombre);
    
    cout << "Dia de nacimiento (1-31): ";
    cin >> dia;
    
    cout << "Mes de nacimiento (1-12): ";
    cin >> mes;
    
    cout << "Anio de nacimiento (4 digitos): ";
    cin >> anio;
    
    // Obtener primera letra del apellido paterno
    char letra1 = paterno[0];
    
    // Encontrar primera vocal interna del apellido paterno
    char vocal = 'X';
    for(int i = 1; i < paterno.length(); i++) {
        char letra = paterno[i];
        if(letra == 'A'|| letra =='E' || letra == 'I' || letra == 'O' || letra == 'U') {
            vocal = letra;
            break;
        }
    }
    // Obtener primera letra del apellido materno
    char letraMaterno = materno[0];
    
    // Obtener primera letra del nombre
    char letraNombre = nombre[0];
    
    // Generar RFC sin verificar palabrasofensivas
    string rfc;
    rfc += letra1;
    rfc += vocal;
    rfc += letraMaterno;
    rfc += letraNombre;
    
    // Agregar fecha (ultimos 2 digitos del año)
    string anioStr = to_string(anio);
    rfc += anioStr.substr(anioStr.length()-2);
    
    // Agregar mes (siempre 2 digitos)
    if(mes < 10) rfc += "0" + to_string(mes);
    else rfc += to_string(mes);
    
    // Agregar dia (siempre 2 digitos)
    if(dia < 10) rfc += "0" + to_string(dia);
    else rfc += to_string(dia);
    
    // Verificar si el RFC contiene palabras ofensivas
    if(esPalabraOfensiva(rfc)) {
        cout << "AVISO: El RFC contiene una palabra ofensiva, se reemplazara con X.\n";
        rfc[3] = 'X'; // Reemplazamos la 4ta letra (inicial del nombre)
    }
    
    // Mostrar el RFC generado
    cout << "Tu RFC es: " << rfc << endl;
    
    return 0;
}