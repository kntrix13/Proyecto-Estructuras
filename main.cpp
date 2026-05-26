#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>
using namespace std;

//lista de comandos
//cargar_comandos, cargar_elementos, agregar_movimiento, agregar_analisis, agregar_elemento, guardar, simular_comandos, ubicar_elementos, en_cuadrante, crear_mapa, ruta_m
// g++ -std=c++11 -Wall -Wextra main.cpp -o programa
// ./programa
const double PI = 3.1416;

struct Coordenada {
    double x;
    double y;
};

struct Comando {
    string tipo;
    double magnitud;
    string unidad;
    string accion;
    string objeto;
    string comentario;
};

struct ListaComandos {
    vector<Comando> lista;
};

struct Elemento {
    string tipo;
    double tamanio;
    string unidad;
    Coordenada ubicacion;
};

struct ListaElemento {
    vector<Elemento> lista;
};

struct NodoArbol {
    Elemento dato;
    double clave;
    NodoArbol* hijoIzquierdo;
    NodoArbol* hijoDerecho;
};

struct ArbolElemento {
    NodoArbol* raizArbol;
};

struct Curiosity {
    ListaComandos listaComandos;
    ListaElemento listaElementos;
    ArbolElemento arbolElementos;
};

Curiosity curiosity;

NodoArbol* crearNodo(Elemento elemento) {
    NodoArbol* nuevo = new NodoArbol;
    nuevo->dato = elemento;
    nuevo->clave = elemento.ubicacion.x;
    nuevo->hijoIzquierdo = NULL;
    nuevo->hijoDerecho = NULL;
    return nuevo;
}

void insertarNodo(NodoArbol*& raiz, Elemento elemento) {
    if (raiz == NULL) {
        raiz = crearNodo(elemento);
        return;
    }

    if (elemento.ubicacion.x < raiz->clave) {
        insertarNodo(raiz->hijoIzquierdo, elemento);
    } else {
        insertarNodo(raiz->hijoDerecho, elemento);
    }
}

double distanciaEuclidiana(Coordenada p1, Coordenada p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

double distanciaManhattan(Coordenada p1, Coordenada p2) {
    return fabs(p2.x - p1.x) + fabs(p2.y - p1.y);
}

bool esNumero(const string& texto) {
    if (texto.empty()) {
        return false;
    }

    stringstream ss(texto);
    double valor;
    char sobrante;

    if (!(ss >> valor)) {
        return false;
    }

    if (ss >> sobrante) {
        return false;
    }

    return true;
}

vector<string> dividir(const string& linea) {
    vector<string> resultado;
    string actual = "";
    bool enComillasSimples = false;

    for (size_t i = 0; i < linea.size(); i++) {
        char c = linea[i];

        if (c == '\'') {
            enComillasSimples = !enComillasSimples;
            continue;
        }

        if (c == ' ' && !enComillasSimples) {
            if (!actual.empty()) {
                resultado.push_back(actual);
                actual = "";
            }
        } else {
            actual += c;
        }
    }

    if (!actual.empty()) {
        resultado.push_back(actual);
    }

    return resultado;
}

double convertirAMetros(double valor, const string& unidad) {

    if (unidad == "cm") return valor / 100.0;
    if (unidad == "dm") return valor / 10.0;
    if (unidad == "m") return valor;
    if (unidad == "km") return valor * 1000.0;

    return valor;
}

double convertirAGrados(double valor, const string& unidad) {

    if (unidad == "grd") return valor;
    if (unidad == "rad") return valor * 180.0 / PI;

    return valor;
}

bool esUnidadElementoValida(string unidad){
    return unidad == "cm" || unidad == "dm" || unidad == "m" || unidad == "km";
}

bool esTipoElementoValido(string tipo){
    return tipo == "roca" || tipo == "crater" || tipo == "monticulo" || tipo == "duna";
}

bool esTipoMovimientoValido(string tipo){
    return tipo == "avanzar" || tipo == "girar";
}

void guardar(vector<string> arr){

    if (arr.size() != 3){
        cout << "(Formato erróneo) La información del comando no corresponde a los datos esperados (tipo_archivo, nombre_archivo)." << endl;
        return;
    }

    string tipo_archivo = arr[1];
    string nombre_archivo = arr[2];

    if (tipo_archivo != "comandos" && tipo_archivo != "elementos"){
        cout << "(Formato erróneo) La información del comando no corresponde a los datos esperados (tipo_archivo, nombre_archivo)." << endl;
        return;
    }

    if (tipo_archivo == "comandos") {

        if (curiosity.listaComandos.lista.empty()) {
            cout << "(No hay información) La información requerida no está almacenada en memoria." << endl;
            return;
        }

        ofstream archivo(nombre_archivo.c_str());

        if (!archivo.is_open()) {
            cout << "(Problemas en archivo) Error guardando en " << nombre_archivo << "." << endl;
            return;
        }

        for (size_t i = 0; i < curiosity.listaComandos.lista.size(); i++) {
            if (curiosity.listaComandos.lista[i].accion == "movimiento") {
                archivo << curiosity.listaComandos.lista[i].tipo << " "
                        << curiosity.listaComandos.lista[i].magnitud << " "
                        << curiosity.listaComandos.lista[i].unidad << endl;
            }
            else if (curiosity.listaComandos.lista[i].accion == "analisis") {
                archivo << curiosity.listaComandos.lista[i].tipo << " "
                        << curiosity.listaComandos.lista[i].objeto;

                if (!curiosity.listaComandos.lista[i].comentario.empty()) {
                    archivo << " '" << curiosity.listaComandos.lista[i].comentario << "'";
                }

                archivo << endl;
            }
        }

        archivo.close();
        cout << "(Escritura exitosa) La información ha sido guardada en " << nombre_archivo << "." << endl;
        return;
    }

    if (tipo_archivo == "elementos") {

        if (curiosity.listaElementos.lista.empty()) {
            cout << "(No hay información) La información requerida no está almacenada en memoria." << endl;
            return;
        }

        ofstream archivo(nombre_archivo.c_str());

        if (!archivo.is_open()) {
            cout << "(Problemas en archivo) Error guardando en " << nombre_archivo << "." << endl;
            return;
        }

        for (size_t i = 0; i < curiosity.listaElementos.lista.size(); i++) {
            archivo << curiosity.listaElementos.lista[i].tipo << " "
                    << curiosity.listaElementos.lista[i].tamanio << " "
                    << curiosity.listaElementos.lista[i].unidad << " "
                    << curiosity.listaElementos.lista[i].ubicacion.x << " "
                    << curiosity.listaElementos.lista[i].ubicacion.y << endl;
        }

        archivo.close();
        cout << "(Escritura exitosa) La información ha sido guardada en " << nombre_archivo << "." << endl;
    }
}

void ayudaComandos(string comando) {

    if (comando == "cargar_comandos") { 
        cout << "Uso: cargar_comandos <nombre_archivo>." << endl;
        cout << "Carga desde un archivo una lista de comandos en memoria." << endl;

    } else if (comando == "cargar_elementos") { 
        cout << "Uso: cargar_elementos <nombre_archivo>." << endl;
        cout << "Carga desde un archivo una lista de elementos en memoria." << endl;

    } else if (comando == "agregar_movimiento") { 
        cout << "Uso: agregar_movimiento <tipo_mov> <magnitud> <unidad_med>." << endl;
        cout << "Agrega un movimiento que el robot ejecutará en la simulación." << endl;
        cout << "<tipo_mov> : avanzar / girar" << endl;

    } else if (comando == "agregar_analisis") { 
        cout << "Uso: agregar_analisis <tipo_analisis> <objeto> <comentario>." << endl;
        cout << "Agrega un comando de análisis sobre un objeto." << endl;
        cout << "<tipo_analisis> : fotografiar / composicion / perforar." << endl;

    } else if (comando == "agregar_elemento") { 
        cout << "Uso: agregar_elemento <tipo_comp> <tamanio> <unidad_med> <coordX> <coordY>." << endl;
        cout << "Agrega un elemento del terreno en una posición." << endl;
        cout << "<tipo_comp> : roca / crater / monticulo / duna." << endl;
        cout << "<unidad_med> : cm / dm / m / km." << endl;

    } else if (comando == "guardar") { 
        cout << "Uso: guardar <tipo_archivo> <nombre_archivo>." << endl;
        cout << "Guarda en un archivo los comandos o elementos almacenados en memoria." << endl;

    } else if (comando == "simular_comandos") { 
        cout << "Uso: simular_comandos <coordX> <coordY>." << endl;
        cout << "Simula la ejecución de los comandos de movimiento desde una posición inicial." << endl;

    } else if (comando == "ubicar_elementos") { 
        cout << "Uso: ubicar_elementos." << endl;
        cout << "Ubica los elementos almacenados en memoria." << endl;

    } else if (comando == "en_cuadrante") { 
        cout << "Uso: en_cuadrante <coordX1> <coordX2> <coordY1> <coordY2>." << endl;
        cout << "Muestra los elementos ubicados dentro de un cuadrante." << endl;

    } else if (comando == "crear_mapa") { 
        cout << "Uso: crear_mapa <coeficiente_conectividad>." << endl;
        cout << "Genera un mapa de conectividad entre elementos." << endl;

    } else if (comando == "ruta_mas_larga") { 
        cout << "Uso: ruta_mas_larga." << endl;
        cout << "Calcula la ruta más larga dentro del mapa generado." << endl;

    } else if (comando == "salir") { 
        cout << "Uso: salir." << endl;
        cout << "Finaliza la ejecución del programa." << endl;

    } else { 
        cout << "El comando ingresado no existe. Intente de nuevo." << endl;
    }
}

bool esUnidadMovimientoValida(string tipo, string unidad){
    if (tipo == "avanzar"){
        return unidad == "cm" || unidad == "dm" || unidad == "m" || unidad == "km";
    }

    if (tipo == "girar"){
        return unidad == "grd" || unidad == "rad";
    }

    return false;
}

bool esTipoAnalisisValido(string tipo){
    return tipo == "fotografiar" || tipo == "composicion" || tipo == "perforar";
}

void cargar_comandos(vector<string> arr) {

    if (arr.size() != 2) {
        cout << "(Formato erróneo) La información del comando no corresponde a los datos esperados (nombre_archivo)." << endl;
        return;
    }

    string nombre_archivo = arr[1];
    ifstream archivo(nombre_archivo.c_str());

    if (!archivo.is_open()) {
        cout << "(Archivo erróneo) " << nombre_archivo << " no se encuentra o no puede leerse." << endl;
        return;
    }

    vector<Comando> temporal;
    string linea;
    int cantidad = 0;
    bool archivoTeniaContenido = false;

    while (getline(archivo, linea)) {

        if (linea.empty()) {
            continue;
        }

        archivoTeniaContenido = true;

        vector<string> partes = dividir(linea);

        if (partes.empty()) {
            continue;
        }

        if (partes.size() == 3 && esTipoMovimientoValido(partes[0])) {

            string tipo = partes[0];
            string magnitudStr = partes[1];
            string unidad = partes[2];

            if (!esNumero(magnitudStr)) {
                continue;
            }

            if (!esUnidadMovimientoValida(tipo, unidad)) {
                continue;
            }

            Comando c;
            c.tipo = tipo;
            c.magnitud = stod(magnitudStr);
            c.unidad = unidad;
            c.accion = "movimiento";
            c.objeto = "";
            c.comentario = "";

            temporal.push_back(c);
            cantidad++;
        }
        else if ((partes.size() == 2 || partes.size() == 3) && esTipoAnalisisValido(partes[0])) {

            string tipo = partes[0];
            string objeto = partes[1];
            string comentario = "";

            if (partes.size() == 3) {
                comentario = partes[2];
            }

            Comando c;
            c.tipo = tipo;
            c.magnitud = 0.0;
            c.unidad = "";
            c.accion = "analisis";
            c.objeto = objeto;
            c.comentario = comentario;

            temporal.push_back(c);
            cantidad++;
        }
    }

    archivo.close();

    if (!archivoTeniaContenido) {
        cout << "(Archivo vacío) " << nombre_archivo << " no contiene comandos." << endl;
        return;
    }

    curiosity.listaComandos.lista = temporal;

    cout << "(Resultado exitoso) " << cantidad << " comandos cargados correctamente desde " << nombre_archivo << "." << endl;
}


void cargar_elementos(vector<string> arr) {

    if (arr.size() != 2) {
        cout << "(Formato erróneo) La información del comando no corresponde a los datos esperados (nombre_archivo)." << endl;
        return;
    }

    string nombre_archivo = arr[1];
    ifstream archivo(nombre_archivo.c_str());

    if (!archivo.is_open()) {
        cout << "(Archivo erróneo) " << nombre_archivo << " no se encuentra o no puede leerse." << endl;
        return;
    }

    vector<Elemento> temporal;
    string linea;
    int cantidad = 0;
    bool archivoTeniaContenido = false;

    while (getline(archivo, linea)) {

        if (linea.empty()) {
            continue;
        }

        archivoTeniaContenido = true;

        stringstream ss(linea);

        string tipo, tamanioStr, unidad, xStr, yStr;
        ss >> tipo >> tamanioStr >> unidad >> xStr >> yStr;

        if (tipo.empty() || tamanioStr.empty() || unidad.empty() || xStr.empty() || yStr.empty()) {
            continue;
        }

        if (!esTipoElementoValido(tipo)) {
            continue;
        }

        if (!esUnidadElementoValida(unidad)) {
            continue;
        }

        if (!esNumero(tamanioStr) || !esNumero(xStr) || !esNumero(yStr)) {
            continue;
        }

        Elemento e;
        e.tipo = tipo;
        e.tamanio = stod(tamanioStr);
        e.unidad = unidad;
        e.ubicacion.x = stod(xStr);
        e.ubicacion.y = stod(yStr);

        temporal.push_back(e);
        cantidad++;
    }

    archivo.close();

    if (!archivoTeniaContenido) {
        cout << "(Archivo vacío) " << nombre_archivo << " no contiene elementos." << endl;
        return;
    }

    curiosity.listaElementos.lista = temporal;

    cout << "(Resultado exitoso) " << cantidad << " elementos cargados correctamente desde " << nombre_archivo << "." << endl;
}


void agregar_movimiento(vector<string> arr) {
    if (arr.size() != 4) {
        cout << "(Formato erróneo) La información del movimiento no corresponde a los datos esperados (tipo, magnitud, unidad)." << endl;
        return;
    }

    string tipo_mov = arr[1];
    string magnitudStr = arr[2];
    string unidad_med = arr[3];

    if (tipo_mov != "avanzar" && tipo_mov != "girar") {
        cout << "(Formato erróneo) La información del movimiento no corresponde a los datos esperados (tipo, magnitud, unidad)." << endl;
        return;
    }

    if (!esNumero(magnitudStr)) {
        cout << "(Formato erróneo) La información del movimiento no corresponde a los datos esperados (tipo, magnitud, unidad)." << endl;
        return;
    }

    if (tipo_mov == "avanzar") {
        if (unidad_med != "cm" && unidad_med != "dm" &&
            unidad_med != "m"  && unidad_med != "km") {
            cout << "(Formato erróneo) La información del movimiento no corresponde a los datos esperados (tipo, magnitud, unidad)." << endl;
            return;
        }
    } else {
        if (unidad_med != "grd" && unidad_med != "rad") {
            cout << "(Formato erróneo) La información del movimiento no corresponde a los datos esperados (tipo, magnitud, unidad)." << endl;
            return;
        }
    }

    Comando nuevo;
    nuevo.tipo = tipo_mov;
    nuevo.magnitud = stod(magnitudStr);
    nuevo.unidad = unidad_med;
    nuevo.accion = "movimiento";
    nuevo.objeto = "";
    nuevo.comentario = "";

    curiosity.listaComandos.lista.push_back(nuevo);

    cout << "(Resultado exitoso) El comando de movimiento ha sido agregado exitosamente." << endl;
}

void agregar_analisis(vector<string> arr) {
    if (arr.size() != 3 && arr.size() != 4) {
        cout << "(Formato erróneo) La información del análisis no corresponde a los datos esperados (tipo, objeto, comentario)." << endl;
        return;
    }

    string tipo_analisis = arr[1];
    string objeto = arr[2];
    string comentario = "";

    if (tipo_analisis != "fotografiar" &&
        tipo_analisis != "composicion" &&
        tipo_analisis != "perforar") {
        cout << "(Formato erróneo) La información del análisis no corresponde a los datos esperados (tipo, objeto, comentario)." << endl;
        return;
    }

    if (arr.size() == 4) {
        comentario = arr[3];
    }

    Comando nuevo;
    nuevo.tipo = tipo_analisis;
    nuevo.magnitud = 0.0;
    nuevo.unidad = "";
    nuevo.accion = "analisis";
    nuevo.objeto = objeto;
    nuevo.comentario = comentario;

    curiosity.listaComandos.lista.push_back(nuevo);

    cout << "(Resultado exitoso) El comando de análisis ha sido agregado exitosamente." << endl;
}


void agregar_elemento(vector<string> arr) {
    if (arr.size() != 6) {
        cout << "(Formato erróneo) La información del elemento no corresponde a los datos esperados (tipo, tamaño, unidad, x, y)." << endl;
        return;
    }

    string tipo = arr[1];
    string tamanioStr = arr[2];
    string unidad = arr[3];
    string xStr = arr[4];
    string yStr = arr[5];

    if (tipo != "roca" && tipo != "crater" &&
        tipo != "monticulo" && tipo != "duna") {
        cout << "(Formato erróneo) La información del elemento no corresponde a los datos esperados (tipo, tamaño, unidad, x, y)." << endl;
        return;
    }

    if (!esNumero(tamanioStr) || !esNumero(xStr) || !esNumero(yStr)) {
        cout << "(Formato erróneo) La información del elemento no corresponde a los datos esperados (tipo, tamaño, unidad, x, y)." << endl;
        return;
    }

    if (unidad != "cm" && unidad != "dm" &&
        unidad != "m"  && unidad != "km") {
        cout << "(Formato erróneo) La información del elemento no corresponde a los datos esperados (tipo, tamaño, unidad, x, y)." << endl;
        return;
    }

    Elemento nuevo;
    nuevo.tipo = tipo;
    nuevo.tamanio = stod(tamanioStr);
    nuevo.unidad = unidad;
    nuevo.ubicacion.x = stod(xStr);
    nuevo.ubicacion.y = stod(yStr);

    curiosity.listaElementos.lista.push_back(nuevo);

    cout << "(Resultado exitoso) El elemento ha sido agregado exitosamente." << endl;
}
void simular_comandos(vector<string> arr) {

    if (arr.size() != 3) {
        cout << "(Formato erróneo) La información no corresponde a los datos esperados (coordX, coordY)." << endl;
        return;
    }

    if (!esNumero(arr[1]) || !esNumero(arr[2])) {
        cout << "(Formato erróneo) La información no corresponde a los datos esperados (coordX, coordY)." << endl;
        return;
    }

    if (curiosity.listaComandos.lista.empty()) {
        cout << "(No hay información) La información requerida no está almacenada en memoria." << endl;
        return;
    }

    double xInicial = stod(arr[1]);
    double yInicial = stod(arr[2]);

    double xActual = xInicial;
    double yActual = yInicial;
    double angulo = 0.0;

    for (size_t i = 0; i < curiosity.listaComandos.lista.size(); i++) {
        if (curiosity.listaComandos.lista[i].accion != "movimiento") {
            continue;
        }

        if (curiosity.listaComandos.lista[i].tipo == "girar") {
            angulo += convertirAGrados(curiosity.listaComandos.lista[i].magnitud,
                                       curiosity.listaComandos.lista[i].unidad);
        }
        else if (curiosity.listaComandos.lista[i].tipo == "avanzar") {
            double distancia = convertirAMetros(curiosity.listaComandos.lista[i].magnitud,
                                                curiosity.listaComandos.lista[i].unidad);
            double anguloRad = angulo * PI / 180.0;

            xActual += distancia * cos(anguloRad);
            yActual += distancia * sin(anguloRad);
        }
    }

    cout << fixed << setprecision(2);
    cout << "(Resultado exitoso) La simulación de los comandos, a partir de la posición ("
         << xInicial << "," << yInicial << "), deja al robot en la nueva posición ("
         << xActual << "," << yActual << ")." << endl;
}

void ubicar_elementos(vector<string> arr){

    if (arr.size() != 1) {
        cout << "(Formato erróneo) El comando no requiere argumentos." << endl;
        return;
    }

    if (curiosity.listaElementos.lista.empty()) {
        cout << "(No hay información) La información requerida no está almacenada en memoria." << endl;
        return;
    }

    curiosity.arbolElementos.raizArbol = NULL;

    for (size_t i = 0; i < curiosity.listaElementos.lista.size(); i++) {
        insertarNodo(curiosity.arbolElementos.raizArbol, curiosity.listaElementos.lista[i]);
    }

    cout << "(Resultado exitoso) Los elementos han sido ubicados exitosamente." << endl;
}

void buscarEnCuadrante(NodoArbol* nodo, double x1, double x2, double y1, double y2, vector<Elemento>& encontrados) {
    if (nodo == NULL) {
        return;
    }

    if (nodo->clave > x1) {
        buscarEnCuadrante(nodo->hijoIzquierdo, x1, x2, y1, y2, encontrados);
    }

    double x = nodo->dato.ubicacion.x;
    double y = nodo->dato.ubicacion.y;

    if (x >= x1 && x <= x2 && y >= y1 && y <= y2) {
        encontrados.push_back(nodo->dato);
    }

    if (nodo->clave < x2) {
        buscarEnCuadrante(nodo->hijoDerecho, x1, x2, y1, y2, encontrados);
    }
}

void en_cuadrante(vector<string> arr){

    if (arr.size() != 5){
        cout << "(Formato erróneo) La información del cuadrante no corresponde a los datos esperados (x1, x2, y1, y2)." << endl;
        return;
    }

    if (!esNumero(arr[1]) || !esNumero(arr[2]) || !esNumero(arr[3]) || !esNumero(arr[4])) {
        cout << "(Formato erróneo) La información del cuadrante no corresponde a los datos esperados (x1, x2, y1, y2)." << endl;
        return;
    }

    double x1 = stod(arr[1]);
    double x2 = stod(arr[2]);
    double y1 = stod(arr[3]);
    double y2 = stod(arr[4]);

    if (x1 >= x2 || y1 >= y2) {
        cout << "(Formato erróneo) La información del cuadrante no corresponde a los datos esperados (x1, x2, y1, y2)." << endl;
        return;
    }

    if (curiosity.arbolElementos.raizArbol == NULL) {
        cout << "(No hay información) Los elementos no han sido ubicados todavía (con el comando ubicar_elementos)." << endl;
        return;
    }

    vector<Elemento> encontrados;
    buscarEnCuadrante(curiosity.arbolElementos.raizArbol, x1, x2, y1, y2, encontrados);

    cout << "(Resultado exitoso) Los elementos ubicados en el cuadrante solicitado son:" << endl;

    if (encontrados.empty()) {
        cout << "Ninguno." << endl;
        return;
    }

    for (size_t i = 0; i < encontrados.size(); i++) {
        cout << encontrados[i].tipo << " "
             << encontrados[i].tamanio << " "
             << encontrados[i].unidad << " "
             << encontrados[i].ubicacion.x << " "
             << encontrados[i].ubicacion.y << endl;
    }
}

void crear_mapa(vector<string> arr) {

    if (arr.size() != 2) {
        cout << "(Formato erróneo) El comando no tiene el formato correcto." << endl;
        return;
    }

    double coeficiente;

    try {
        coeficiente = stod(arr[1]);
    } catch (...) {
        cout << "(Formato erróneo) coeficiente de conectividad inválido." << endl;
        return;
    }

    if (coeficiente <= 0 || coeficiente > 1) {
        cout << "(Formato erróneo) coeficiente de conectividad inválido." << endl;
        return;
    }

    cout << "(No hay información) La información requerida no está almacenada en memoria." << endl;
}
void ruta_mas_larga(vector<string> arr){

    if (arr.size() != 1){
        cout<<"(Formato erróneo) El comando no requiere argumentos."<<endl;
        return;
    }

    cout<<"(No hay información) El mapa no ha sido generado todavía (con el comando crear_mapa)."<<endl;
}

    int main() {

        curiosity.arbolElementos.raizArbol = NULL;

        string comando;
        vector<string> arr;

        cout << "Bienvenido/a" << endl;

        while (true) {
            cout << "$ ";
            getline(cin, comando);

            if (comando.empty())
                continue;

            arr = dividir(comando);
           if (arr.size() == 0){
            continue;}

            if (arr[0] == "ayuda") {
                if (arr.size() == 1) {
                    cout << "Los comandos disponibles son:" << endl;
                    cout << "cargar_comandos" << endl;
                    cout << "cargar_elementos" << endl;
                    cout << "agregar_movimiento" << endl;
                    cout << "agregar_analisis" << endl;
                    cout << "agregar_elemento" << endl;
                    cout << "guardar" << endl;
                    cout << "simular_comandos" << endl;
                    cout << "ubicar_elementos" << endl;
                    cout << "en_cuadrante" << endl;
                    cout << "crear_mapa" << endl;
                    cout << "ruta_mas_larga" << endl;
                    cout << "salir" << endl;
                } else {
                    ayudaComandos(arr[1]);
                }
            }

            else if(arr[0] == "cargar_comandos")
                cargar_comandos(arr);
            else if(arr[0] == "cargar_elementos")
                cargar_elementos(arr);
            else if(arr[0] == "agregar_movimiento")
                agregar_movimiento(arr);
            else if(arr[0] == "agregar_analisis")
                agregar_analisis(arr);
            else if(arr[0] == "agregar_elemento")
                agregar_elemento(arr);
            else if(arr[0] == "guardar")
                guardar(arr);
            else if(arr[0] == "simular_comandos")
                simular_comandos(arr);
            else if(arr[0] == "ubicar_elementos")
                ubicar_elementos(arr);
            else if(arr[0] == "en_cuadrante")
                en_cuadrante(arr);
            else if(arr[0] == "crear_mapa")
                crear_mapa(arr);
            else if(arr[0] == "ruta_mas_larga")
                ruta_mas_larga(arr);
            else if(arr[0] == "salir")
                break;

            else
                cout << "Comando desconocido. Use 'ayuda' o 'ayuda <comando>'." << endl;
        }

        return 0;
    }