// =============================================================
// WattControl v3 - Gestor de energia de un negocio (El Nino 2026)
// Evidencia 3: una semana real con funciones, sobrecarga y matrices
// Negocio: TALLER DE MECANIZADO (ultimo digito 2 - 3)
// =============================================================
// --- Librerias --------------------------------------------------------------
// iostream: cout y cin
#include <iostream>
// iomanip: setw y setprecision
#include <iomanip>
// string: el tipo string y sus funciones (empty, length, at)
#include <string>
// cstdlib: rand() y srand()
#include <cstdlib>
// cctype: isalpha() y isupper() para validar textos
#include <cctype>

using namespace std;

// --- Directivas del preprocesador -------------------------------------------
// Horas de la simulacion: un dia
#define HORAS_DIA 24
// Dias de la semana real
#define DIAS_SEMANA 7
// Cuantas cargas tiene el negocio: 1 critica + 2 aplazables
#define MAX_CARGAS 3
// Semilla de rand(): misma semilla, mismos embalses y fallas
#define SEMILLA 7

// =============================================================
// CONSTANTES DEL NEGOCIO (si cambia el negocio, solo se cambia este bloque)
// Valores de la tabla de la seccion 3 del proyecto de aula (taller de mecanizado)
// =============================================================
const string NOMBRE_NEGOCIO = "Taller de mecanizado";
// Nombres de las cargas
const string NOMBRE_CRITICA = "Iluminacion";
const string NOMBRE_APLAZABLE_1 = "Torno CNC";
const string NOMBRE_APLAZABLE_2 = "Compresor";
// kW de cada carga
const float POTENCIA_CRITICA = 1.5;
const float POTENCIA_APLAZABLE_1 = 7.5;
const float POTENCIA_APLAZABLE_2 = 3.0;
// kW: potencia contratada
const float POTENCIA_CONTRATADA = 10.0;
// COP/kWh: si el precio pasa de aqui, la energia esta cara
const float PRECIO_CARO = 750.0;
// Horas minimas de funcionamiento al dia de cada aplazable
// Torno CNC: 6 h (3/4 de un turno de 8 h). Compresor: 4 h (apoyo intermitente)
const int HORAS_MIN_APLAZABLE_1 = 6;
const int HORAS_MIN_APLAZABLE_2 = 4;

// =============================================================
// CONSTANTES GENERALES (iguales para todos los negocios)
// =============================================================
// La hora pico va de 18 h a 20 h (incluidas)
const int PICO_INICIO = 18;
const int PICO_FIN = 20;
// %: por debajo de este nivel de embalses hay riesgo de racionamiento
const float NIVEL_ALERTA_EMBALSES = 40.0;
// COP/kWh: con embalses bajos, por encima de este precio hay emergencia de racionamiento
const float PRECIO_EMERGENCIA = 1500.0;
// 1 de cada 20 lecturas del precio falla
const int FALLA_CADA = 20;
// Rango (%) de los embalses que genera el Mercado al azar
const int EMBALSE_MIN = 35;
const int EMBALSE_MAX = 85;
// Posicion de la carga critica en el arreglo de cargas
const int INDICE_CRITICA = 0;
// Limites de las lecturas manuales
const int HORA_MIN = 0;
const int HORA_MAX = 23;
const float EMBALSE_PORC_MIN = 0;
const float EMBALSE_PORC_MAX = 100;
// Reglas de los textos (nombre del negocio y del responsable)
const int LETRAS_MINIMAS = 3;
// Meses de 4 semanas: para proyectar el ahorro mensual
const int SEMANAS_MES = 4;
// Dias de la semana real (XM, 21 al 27 de septiembre de 2026)
const string NOMBRES_DIAS[DIAS_SEMANA] = {"Lun 21", "Mar 22", "Mie 23", "Jue 24", "Vie 25", "Sab 26", "Dom 27"};

// =============================================================
// FUNCIONES PROPIAS (con parametros y valor de retorno)
// =============================================================

// FUNCION SOBRECARGADA (mismo nombre, parametros distintos)
// Version 1: costo de UNA hora = kW x precio (COP)
float costo(float kW, float precio) {
    return kW * precio;
}

// Version 2: costo de VARIAS horas = suma de un arreglo de costos (COP)
float costo(float costos[], int n) {
    float total = 0;
    for (int i = 0; i < n; i++) total += costos[i];
    return total;
}

// Promedio de los n valores de un arreglo
float promedio(float valores[], int n) {
    if (n == 0) return 0;
    return costo(valores, n) / n;
}

// Posicion del valor mayor de un arreglo (la primera si hay empate)
int posicionMayor(float valores[], int n) {
    int mayor = 0;
    for (int i = 1; i < n; i++) {
        if (valores[i] > valores[mayor]) mayor = i;
    }
    return mayor;
}

// Valida un texto con las funciones de string: devuelve true si es valido;
// si no, deja en motivo la razon del rechazo
bool textoValido(string texto, string &motivo) {
    // empty(): que no este vacio
    if (texto.empty()) {
        motivo = "No puede estar vacio.";
        return false;
    }
    // at(0): la primera letra debe ser mayuscula
    if (!isupper((unsigned char)texto.at(0))) {
        motivo = "Debe empezar con mayuscula.";
        return false;
    }
    // length() y at(i): minimo LETRAS_MINIMAS letras
    int letras = 0;
    for (int i = 0; i < (int)texto.length(); i++) {
        if (isalpha((unsigned char)texto.at(i))) letras++;
    }
    if (letras < LETRAS_MINIMAS) {
        motivo = "Debe tener minimo " + to_string(LETRAS_MINIMAS) + " letras.";
        return false;
    }
    return true;
}

// Pide un texto por consola hasta que sea valido
string pedirTexto(string pregunta) {
    string texto, motivo;
    do {
        cout << pregunta;
        getline(cin, texto);
        if (!textoValido(texto, motivo)) cout << "  Texto invalido. " << motivo << endl;
    } while (!textoValido(texto, motivo));
    return texto;
}

// Pide un numero y repite si el usuario escribe letras
float leerNumero(string mensaje) {
    float numero;
    cout << mensaje;
    while (!(cin >> numero)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "  Escriba un numero: ";
    }
    return numero;
}

// =============================================================
// Clase base abstracta Carga
// =============================================================
class Carga {
protected:
    // Nombre de la carga
    string nombre;
    // Potencia en kW
    float potenciaKW;
    // true si esta encendida en esta hora
    bool encendida;
    // Horas que ha estado encendida
    int horasUso;

public:
    Carga(string n, float p) {
        nombre = n;
        potenciaKW = p;
        encendida = false;
        horasUso = 0;
    }

    // Destructor virtual: obligatorio en una clase base con metodos virtuales
    virtual ~Carga() {}

    // Polimorfismo: metodo virtual puro; cada hija aplica su propia regla.
    // Esto hace que Carga sea ABSTRACTA
    virtual bool debeEncender(int hora, float precio, float embalses) = 0;

    // Por defecto una carga cumple su minimo; la aplazable lo reemplaza
    virtual bool cumpleMinimo() { return true; }

    void encender() {
        encendida = true;
        horasUso++;
    }

    void apagar() { encendida = false; }

    // Deja la carga como nueva (para empezar un dia nuevo)
    void reiniciar() {
        encendida = false;
        horasUso = 0;
    }

    // Costo de esta hora: kW x precio si esta encendida, 0 si no
    float costoHora(float precio) {
        if (encendida) return costo(potenciaKW, precio);
        return 0;
    }

    string getNombre() { return nombre; }
    float getPotencia() { return potenciaKW; }
    bool estaEncendida() { return encendida; }
    int getHorasUso() { return horasUso; }
};

// =============================================================
// Herencia: CargaCritica ES UNA Carga (nunca se apaga)
// =============================================================
class CargaCritica : public Carga {
public:
    CargaCritica(string n, float p) : Carga(n, p) {}

    // Regla 1: la critica siempre permanece encendida
    bool debeEncender(int hora, float precio, float embalses) override {
        return true;
    }
};

// =============================================================
// Herencia: CargaAplazable ES UNA Carga (se aplaza en pico, con energia cara
// o con embalses bajos)
// =============================================================
class CargaAplazable : public Carga {
private:
    // Horas minimas que debe funcionar al dia
    int horasMinimas;

public:
    CargaAplazable(string n, float p, int hMin) : Carga(n, p) {
        horasMinimas = hMin;
    }

    // Reglas 2 a 5 en una sola condicion compuesta:
    // se APLAZA si embalses < 40 % || es hora pico || precio > precio caro.
    // Se enciende si NO ocurre ninguna de las tres (regla 5)
    bool debeEncender(int hora, float precio, float embalses) override {
        bool horaPico = hora >= PICO_INICIO && hora <= PICO_FIN;
        return !(embalses < NIVEL_ALERTA_EMBALSES || horaPico || precio > PRECIO_CARO);
    }

    // true si ya funciono las horas minimas del dia
    bool cumpleMinimo() override {
        return horasUso >= horasMinimas;
    }
};

// =============================================================
// Medidor: parte del Negocio (composicion)
// =============================================================
class Medidor {
private:
    // kWh acumulados y costo acumulado (COP)
    float kWhTotal;
    float costoTotal;

public:
    Medidor() {
        kWhTotal = 0;
        costoTotal = 0;
    }

    // Suma una hora de consumo: kW x 1 h = kWh; costo = kWh x precio
    void acumular(float kW, float precio) {
        kWhTotal += kW;
        costoTotal += costo(kW, precio);
    }

    void reiniciar() {
        kWhTotal = 0;
        costoTotal = 0;
    }

    float getKWh() { return kWhTotal; }
    float getCosto() { return costoTotal; }
};

// =============================================================
// Mercado: guarda la semana real de precios y da el nivel de los embalses
// (asociacion: el Negocio lo conoce y le pide datos)
// =============================================================
class Mercado {
private:
    // MATRIZ de precios reales de bolsa (COP/kWh), XM 21 al 27 de septiembre de 2026
    // (Anexo B). La fila es el dia (0 = lunes) y la columna es la hora (0 a 23)
    int PRECIOS[DIAS_SEMANA][HORAS_DIA];

public:
    Mercado() : PRECIOS{
        // Lun 21
        {398,398,461,502,502,511,511,502,511,502,511,565,565,565,596,596,753,753,1093,1093,884,753,596,565},
        // Mar 22
        {415,415,421,499,499,538,538,510,499,499,538,573,538,573,661,712,1040,712,1611,837,860,712,661,661},
        // Mie 23
        {463,465,465,465,465,467,465,467,465,465,465,465,465,465,504,648,656,656,1612,1273,940,656,648,580},
        // Jue 24
        {569,569,569,569,569,569,569,569,569,495,569,569,569,569,712,712,712,712,1601,1601,928,712,712,712},
        // Vie 25
        {526,526,526,526,526,537,537,642,537,537,537,642,537,970,970,970,970,970,1603,1603,970,970,970,833},
        // Sab 26
        {584,584,598,603,603,640,640,603,598,598,598,705,705,705,705,705,705,705,1602,751,705,705,640,598},
        // Dom 27
        {456,570,518,609,609,609,570,456,456,456,456,456,456,456,609,609,641,644,890,890,890,817,644,620}
    } {}

    // Precio real de un dia y una hora (ya no se genera con rand())
    int precio(int dia, int hora) {
        return PRECIOS[dia][hora];
    }

    // Precio promedio de un dia (usa la funcion promedio)
    float promedioDia(int dia) {
        float valores[HORAS_DIA];
        for (int h = 0; h < HORAS_DIA; h++) valores[h] = PRECIOS[dia][h];
        return promedio(valores, HORAS_DIA);
    }

    // Posicion (dia x 24 + hora) de la hora con el precio de bolsa mas alto
    int horaMasCaraPrecio() {
        float plano[DIAS_SEMANA * HORAS_DIA];
        for (int d = 0; d < DIAS_SEMANA; d++) {
            for (int h = 0; h < HORAS_DIA; h++) plano[d * HORAS_DIA + h] = PRECIOS[d][h];
        }
        return posicionMayor(plano, DIAS_SEMANA * HORAS_DIA);
    }

    // Nivel de los embalses (%) al azar entre EMBALSE_MIN y EMBALSE_MAX
    float nivelEmbalses() {
        return EMBALSE_MIN + rand() % (EMBALSE_MAX - EMBALSE_MIN + 1);
    }
};

// =============================================================
// Negocio: junta todo
// =============================================================
class Negocio {
private:
    // Nombre del negocio y del responsable (validados al iniciar)
    string nombre;
    string responsable;
    // COMPOSICION: el medidor nace y muere con el negocio
    Medidor medidor;
    // AGREGACION: punteros a Carga; las cargas se crean afuera
    Carga* cargas[MAX_CARGAS];
    int numCargas;
    // ASOCIACION: el negocio conoce al mercado y le pide datos
    Mercado* mercado;

    // MATRICES de la ultima semana simulada: costo de cada hora (COP).
    // costos = con gestor; costosSin = sin gestor (las 3 cargas siempre encendidas)
    float costos[DIAS_SEMANA][HORAS_DIA];
    float costosSin[DIAS_SEMANA][HORAS_DIA];
    // Por cada carga: horas de uso en la semana y dias que cumplio su minimo
    int horasSemana[MAX_CARGAS];
    int diasCumplidos[MAX_CARGAS];
    int horasSimuladas, fallas, emergencias;
    bool haySemana;

    // Decide que cargas se encienden en una hora (reglas 1 a 6).
    // Devuelve en excedio si hubo que aplicar la regla 6
    void decidir(int hora, float precio, float embalses, bool decision[], bool &excedio) {
        float kwEncendidos = 0;
        // Polimorfismo: la misma llamada para todas las cargas
        for (int i = 0; i < numCargas; i++) {
            decision[i] = cargas[i]->debeEncender(hora, precio, embalses);
            if (decision[i]) kwEncendidos += cargas[i]->getPotencia();
        }
        excedio = false;
        // Regla 6: si se pasa de la potencia contratada, se apaga la aplazable de mayor potencia
        if (kwEncendidos > POTENCIA_CONTRATADA) {
            int mayor = -1;
            for (int i = 0; i < numCargas; i++) {
                if (i == INDICE_CRITICA) continue;
                if (decision[i] && (mayor == -1 || cargas[i]->getPotencia() > cargas[mayor]->getPotencia())) {
                    mayor = i;
                }
            }
            if (mayor != -1) {
                decision[mayor] = false;
                excedio = true;
            }
        }
    }

    // Deja solo la carga critica encendida (falla de lectura) y devuelve el costo de la hora
    float soloCritica(float precio) {
        float costoFalla = 0;
        for (int i = 0; i < numCargas; i++) {
            if (i == INDICE_CRITICA) {
                cargas[i]->encender();
                costoFalla += cargas[i]->costoHora(precio);
                medidor.acumular(cargas[i]->getPotencia(), precio);
            } else {
                cargas[i]->apagar();
            }
        }
        return costoFalla;
    }

    // Costo con gestor de un dia (suma de sus 24 horas)
    float costoDia(int dia) { return costo(costos[dia], HORAS_DIA); }
    // Costo sin gestor de un dia
    float costoDiaSin(int dia) { return costo(costosSin[dia], HORAS_DIA); }

public:
    Negocio(string n, string r, Mercado* m) {
        nombre = n;
        responsable = r;
        mercado = m;
        numCargas = 0;
        horasSimuladas = 0;
        fallas = 0;
        emergencias = 0;
        haySemana = false;
    }

    // Agrega una carga ya creada afuera (agregacion)
    void agregarCarga(Carga* c) {
        if (numCargas < MAX_CARGAS) {
            cargas[numCargas] = c;
            numCargas++;
        }
    }

    bool hayResultados() { return haySemana; }

    void mostrar() {
        cout << "Negocio " << nombre << " | responsable " << responsable
             << " | potencia contratada " << POTENCIA_CONTRATADA << " kW" << endl;
        for (int i = 0; i < numCargas; i++) {
            cout << "  " << cargas[i]->getNombre() << " (" << cargas[i]->getPotencia() << " kW)" << endl;
        }
    }

    // Costo con gestor de toda la semana (suma de los 7 dias)
    float costoSemana() {
        float porDia[DIAS_SEMANA];
        for (int d = 0; d < DIAS_SEMANA; d++) porDia[d] = costoDia(d);
        return costo(porDia, DIAS_SEMANA);
    }

    // Costo sin gestor de toda la semana
    float costoSemanaSin() {
        float porDia[DIAS_SEMANA];
        for (int d = 0; d < DIAS_SEMANA; d++) porDia[d] = costoDiaSin(d);
        return costo(porDia, DIAS_SEMANA);
    }

    // Dia (0 a 6) con el mayor costo con gestor
    int diaMasCaro() {
        float porDia[DIAS_SEMANA];
        for (int d = 0; d < DIAS_SEMANA; d++) porDia[d] = costoDia(d);
        return posicionMayor(porDia, DIAS_SEMANA);
    }

    // Posicion (dia x 24 + hora) de la hora con el mayor costo con gestor
    int horaMasCara() {
        float plano[DIAS_SEMANA * HORAS_DIA];
        for (int d = 0; d < DIAS_SEMANA; d++) {
            for (int h = 0; h < HORAS_DIA; h++) plano[d * HORAS_DIA + h] = costos[d][h];
        }
        return posicionMayor(plano, DIAS_SEMANA * HORAS_DIA);
    }

    // Opcion 2: que haria cada carga con una lectura (hora, precio, embalses)
    void evaluar(int hora, float precio, float embalses) {
        bool decision[MAX_CARGAS];
        bool excedio;
        if (embalses < NIVEL_ALERTA_EMBALSES) {
            cout << "  ALERTA: riesgo de racionamiento, solo funciona la carga critica" << endl;
        }
        decidir(hora, precio, embalses, decision, excedio);
        for (int i = 0; i < numCargas; i++) {
            cout << "  " << setw(12) << left << cargas[i]->getNombre() << right
                 << (decision[i] ? "ENCENDER" : "APLAZAR") << endl;
        }
        if (excedio) {
            cout << "  ALERTA: se supera la potencia contratada, se apaga la aplazable de mayor potencia" << endl;
        }
    }

    // Opcion 3: simula la semana real (7 dias x 24 horas) con dos for anidados,
    // con gestor y sin gestor
    void simularSemana() {
        // Todo empieza de nuevo
        medidor.reiniciar();
        horasSimuladas = 0;
        fallas = 0;
        emergencias = 0;
        for (int i = 0; i < numCargas; i++) {
            horasSemana[i] = 0;
            diasCumplidos[i] = 0;
        }
        for (int d = 0; d < DIAS_SEMANA; d++) {
            for (int h = 0; h < HORAS_DIA; h++) {
                costos[d][h] = 0;
                costosSin[d][h] = 0;
            }
        }

        // Potencia de todas las cargas juntas (escenario sin gestor)
        float potenciaTotal = 0;
        for (int i = 0; i < numCargas; i++) potenciaTotal += cargas[i]->getPotencia();

        // DOS FOR ANIDADOS: el de afuera recorre los 7 dias (filas) y el de adentro las 24 horas (columnas)
        for (int d = 0; d < DIAS_SEMANA; d++) {
            bool emergencia = false;
            for (int i = 0; i < numCargas; i++) cargas[i]->reiniciar();

            for (int h = 0; h < HORAS_DIA; h++) {
                // ASOCIACION: el negocio le pide los datos al mercado
                float precio = mercado->precio(d, h);
                float embalses = mercado->nivelEmbalses();

                // break: emergencia de racionamiento -> termina el dia
                if (precio > PRECIO_EMERGENCIA && embalses < NIVEL_ALERTA_EMBALSES) {
                    emergencia = true;
                    break;
                }
                horasSimuladas++;

                // Sin gestor: las tres cargas encendidas toda la hora
                costosSin[d][h] = costo(potenciaTotal, precio);

                // continue: falla la lectura del precio -> solo funciona la carga critica
                if (rand() % FALLA_CADA == 0) {
                    costos[d][h] = soloCritica(precio);
                    fallas++;
                    continue;
                }

                // Con gestor: cada carga decide (polimorfismo) y se aplica la regla 6
                bool decision[MAX_CARGAS];
                bool excedio;
                decidir(h, precio, embalses, decision, excedio);

                float kwHora = 0;
                float costoHora = 0;
                for (int i = 0; i < numCargas; i++) {
                    if (decision[i]) cargas[i]->encender();
                    else cargas[i]->apagar();
                    if (cargas[i]->estaEncendida()) kwHora += cargas[i]->getPotencia();
                    costoHora += cargas[i]->costoHora(precio);
                }
                // El medidor acumula los kWh y el costo de la hora
                medidor.acumular(kwHora, precio);
                costos[d][h] = costoHora;
            }

            // Al cerrar el dia: horas de uso y si cada carga cumplio su minimo
            for (int i = 0; i < numCargas; i++) {
                horasSemana[i] += cargas[i]->getHorasUso();
                if (cargas[i]->cumpleMinimo()) diasCumplidos[i]++;
            }

            if (emergencia) {
                emergencias++;
                cout << "  " << NOMBRES_DIAS[d] << ": EMERGENCIA DE RACIONAMIENTO, se corta el dia" << endl;
            }
        }
        haySemana = true;
        cout << "Semana simulada. Vea el reporte con la opcion 4." << endl;
    }

    // Opcion 4: reporte semanal
    void reporte() {
        float costoCon = costoSemana();
        float costoSin = costoSemanaSin();
        float ahorro = costoSin - costoCon;
        int posDia = diaMasCaro();
        int posHora = horaMasCara();
        int posPrecio = mercado->horaMasCaraPrecio();

        cout << fixed << setprecision(0);
        cout << "===== REPORTE SEMANAL: " << nombre << " (responsable " << responsable << ") =====" << endl;
        cout << setw(8) << "Dia" << setw(12) << "Precio prom" << setw(14) << "Con gestor"
             << setw(14) << "Sin gestor" << setw(12) << "Ahorro" << endl;
        for (int d = 0; d < DIAS_SEMANA; d++) {
            cout << setw(8) << NOMBRES_DIAS[d] << setw(12) << mercado->promedioDia(d)
                 << setw(14) << costoDia(d) << setw(14) << costoDiaSin(d)
                 << setw(12) << costoDiaSin(d) - costoDia(d) << endl;
        }
        cout << "Horas simuladas: " << horasSimuladas << " de " << DIAS_SEMANA * HORAS_DIA
             << " | fallas de lectura: " << fallas << " | dias con emergencia: " << emergencias << endl;
        cout << "Dia mas caro (con gestor): " << NOMBRES_DIAS[posDia] << " ($" << costoDia(posDia) << ")" << endl;
        cout << "Hora mas cara (con gestor): " << NOMBRES_DIAS[posHora / HORAS_DIA] << " a las "
             << posHora % HORAS_DIA << " h ($" << costos[posHora / HORAS_DIA][posHora % HORAS_DIA] << ")" << endl;
        cout << "Hora con la energia mas cara: " << NOMBRES_DIAS[posPrecio / HORAS_DIA] << " a las "
             << posPrecio % HORAS_DIA << " h ($" << mercado->precio(posPrecio / HORAS_DIA, posPrecio % HORAS_DIA)
             << " /kWh)" << endl;
        cout << "Energia de la semana: " << medidor.getKWh() << " kWh" << endl;
        cout << "Costo semanal con gestor: $" << costoCon << endl;
        cout << "Costo semanal sin gestor: $" << costoSin << endl;
        cout << "Ahorro semanal:           $" << ahorro;
        if (costoSin > 0) cout << " (" << setprecision(1) << ahorro / costoSin * 100 << " %)";
        cout << setprecision(0) << endl;
        cout << "Ahorro mensual (x" << SEMANAS_MES << "):      $" << ahorro * SEMANAS_MES << endl;
        // Dias en que cada aplazable cumplio sus horas minimas
        for (int i = 0; i < numCargas; i++) {
            if (i == INDICE_CRITICA) continue;
            cout << "  " << setw(12) << left << cargas[i]->getNombre() << right
                 << "cumplio sus horas minimas " << diasCumplidos[i] << " de " << DIAS_SEMANA
                 << " dias (" << horasSemana[i] << " h en la semana)" << endl;
        }
    }
};

// =============================================================
// Funciones del menu (para que main quede corto)
// =============================================================
void mostrarMenu() {
    cout << endl << "===== WattControl v3 =====" << endl;
    cout << "1. Ingresar lectura manual (hora, precio, embalses)" << endl;
    cout << "2. Evaluar decision de cada carga" << endl;
    cout << "3. Simular la semana real (7 dias x 24 horas)" << endl;
    cout << "4. Ver el reporte semanal" << endl;
    cout << "0. Salir" << endl;
}

// Lee la opcion del menu; si no es un numero devuelve -1
int leerOpcion() {
    int opcion;
    cout << "Opcion: ";
    if (!(cin >> opcion)) {
        cin.clear();
        cin.ignore(10000, '\n');
        opcion = -1;
    }
    return opcion;
}

// Opcion 1: pide hora, precio y embalses con validacion (do-while)
void leerLectura(int &hora, float &precio, float &embalses) {
    do {
        hora = (int)leerNumero("Hora (" + to_string(HORA_MIN) + " a " + to_string(HORA_MAX) + "): ");
        if (hora < HORA_MIN || hora > HORA_MAX) cout << "  Hora invalida." << endl;
    } while (hora < HORA_MIN || hora > HORA_MAX);
    do {
        precio = leerNumero("Precio de bolsa (COP/kWh): ");
        if (precio <= 0) cout << "  El precio debe ser mayor que 0." << endl;
    } while (precio <= 0);
    do {
        embalses = leerNumero("Nivel de los embalses (0 a 100 %): ");
        if (embalses < EMBALSE_PORC_MIN || embalses > EMBALSE_PORC_MAX) cout << "  Embalses invalidos." << endl;
    } while (embalses < EMBALSE_PORC_MIN || embalses > EMBALSE_PORC_MAX);
    cout << "Lectura guardada." << endl;
}

// main: crea los objetos, muestra el menu y llama metodos
int main() {
    srand(SEMILLA);

    // Datos del negocio, validados con las funciones de string
    string nombreNegocio = pedirTexto("Nombre del negocio (ej. " + NOMBRE_NEGOCIO + "): ");
    string nombreResponsable = pedirTexto("Nombre del responsable: ");

    // El mercado existe por su cuenta
    Mercado mercado;
    // Las cargas se crean afuera del negocio
    CargaCritica critica(NOMBRE_CRITICA, POTENCIA_CRITICA);
    CargaAplazable aplazable1(NOMBRE_APLAZABLE_1, POTENCIA_APLAZABLE_1, HORAS_MIN_APLAZABLE_1);
    CargaAplazable aplazable2(NOMBRE_APLAZABLE_2, POTENCIA_APLAZABLE_2, HORAS_MIN_APLAZABLE_2);
    // El negocio conoce al mercado (asociacion)
    Negocio negocio(nombreNegocio, nombreResponsable, &mercado);
    // Se le agregan las cargas (agregacion); la critica va primero
    negocio.agregarCarga(&critica);
    negocio.agregarCarga(&aplazable1);
    negocio.agregarCarga(&aplazable2);
    negocio.mostrar();

    // Lectura manual: valores de ejemplo
    int hora = 12;
    float precio = 500, embalses = 70;
    int opcion;

    do {
        mostrarMenu();
        opcion = leerOpcion();

        switch (opcion) {
        case 1:
            leerLectura(hora, precio, embalses);
            break;
        case 2:
            cout << "Hora " << hora << " | precio " << precio << " | embalses " << embalses << " %" << endl;
            negocio.evaluar(hora, precio, embalses);
            break;
        case 3:
            negocio.simularSemana();
            break;
        case 4:
            if (negocio.hayResultados()) negocio.reporte();
            else cout << "Primero simule la semana con la opcion 3." << endl;
            break;
        case 0:
            cout << "Hasta luego." << endl;
            break;
        default:
            cout << "Opcion invalida." << endl;
        }
        if (opcion != 0 && opcion != -1) {
            cout << endl << "Presione Enter para continuar...";
            cin.ignore();
            cin.get();
        }
    } while (opcion != 0);

    return 0;
}
