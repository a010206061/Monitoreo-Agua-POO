#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>

using namespace std;

// --- FUNCIONES BLINDADAS PARA EVITAR BUCLES INFINITOS EN CONSOLA ---
int leerEnteroSeguro(string mensaje) {
    string entrada;
    int valor;
    while (true) {
        cout << mensaje;
        getline(cin, entrada);
        try {
            size_t pos;
            valor = stoi(entrada, &pos);
            if (pos == entrada.size()) {
                return valor;
            }
        }
        catch (...) {}
        cout << "[ERROR] Entrada no valida. Ingresa un numero entero." << endl;
    }
}

float leerFlotanteSeguro(string mensaje) {
    string entrada;
    float valor;
    while (true) {
        cout << mensaje;
        getline(cin, entrada);
        // Reemplaza automaticamente cualquier coma por punto (ej. 7,5 -> 7.5)
        replace(entrada.begin(), entrada.end(), ',', '.');
        try {
            size_t pos;
            valor = stof(entrada, &pos);
            if (pos == entrada.size()) {
                return valor;
            }
        }
        catch (...) {}
        cout << "[ERROR] Valor no valido. Ingresa un numero (ej. 7.5 o 24.0)." << endl;
    }
}

// --- EXCEPCIONES (Mensajeros de error) ---
class AlertaAguaException {
public:
    string mensaje;
    AlertaAguaException(string msj) {
        mensaje = msj;
    }
};

class SensorMalfunctioningException {
public:
    string mensaje;
    SensorMalfunctioningException(string msj) {
        mensaje = msj;
    }
};

// --- INTERFACES (Reglas obligatorias del diagrama UML) ---
class Lectura {
public:
    virtual float leerDatos() = 0;
    virtual ~Lectura() {}
};

class Alerta {
public:
    virtual void generarAlerta() = 0;
    virtual ~Alerta() {}
};

class Reportable {
public:
    virtual void generarReporte() = 0;
    virtual ~Reportable() {}
};

// --- CLASE GLOBAL (Clase padre de todos los sensores) ---
class SensorGlobal : public Lectura {
protected:
    int id;
    string ubicacion;

public:
    SensorGlobal(int idSensor, string ubiSensor) {
        id = idSensor;
        ubicacion = ubiSensor;
    }

    virtual ~SensorGlobal() {}

    int getId() const { return id; }
    string getUbicacion() const { return ubicacion; }

    void mostrarDatosGenerales() {
        cout << "ID: " << id << " | Ubicacion: " << ubicacion << endl;
    }

    virtual float leerDatos() = 0;
    virtual void simularNuevaLectura() = 0;
    virtual string getNombreClase() const = 0;
    virtual string getModeloHardware() const = 0;
    virtual string getUnidad() const = 0;
    virtual string getRangoNormal() const = 0;
    virtual int getPorcentajeBarra() const = 0;
};

// --- CLASES HIJAS ---
class SensorPH : public SensorGlobal, public Alerta, public Reportable {
private:
    float nivelPH;

public:
    SensorPH(int idSensor, string ubiSensor, float phInicial) : SensorGlobal(idSensor, ubiSensor) {
        setNivelPH(phInicial);
    }

    void setNivelPH(float nuevoPH) {
        nivelPH = nuevoPH;
    }

    float getNivelPH() const {
        if (nivelPH < 0.0f || nivelPH > 14.0f) {
            throw SensorMalfunctioningException("FALLA DE SENSOR: Lectura de PH fuera de escala fisica (0-14).");
        }
        return nivelPH;
    }

    void simularNuevaLectura() override {
        int probabilidadFalla = rand() % 10;
        if (probabilidadFalla == 0) {
            nivelPH = 15.2f + (rand() % 35) / 10.0f;
        }
        else {
            nivelPH = 5.5f + (rand() % 48) / 10.0f;
        }
    }

    string getNombreClase() const override { return "SensorPH"; }
    string getModeloHardware() const override { return "Sonda Electroquimica pH-4502C"; }
    string getUnidad() const override { return "pH"; }
    string getRangoNormal() const override { return "6.5 - 8.5 pH"; }

    int getPorcentajeBarra() const override {
        if (nivelPH < 0.0f) return 0;
        if (nivelPH > 14.0f) return 100;
        return static_cast<int>((nivelPH / 14.0f) * 100.0f);
    }

    float leerDatos() override {
        cout << "Calculando el nivel de acidez (PH) en el agua..." << endl;
        return nivelPH;
    }

    void generarAlerta() override {
        float phValido = getNivelPH();
        if (phValido > 8.5f) {
            throw AlertaAguaException("ALERTA: Nivel de PH muy alto (agua alcalina).");
        }
        if (phValido < 6.5f) {
            throw AlertaAguaException("ALERTA: Nivel de PH muy bajo (agua acida).");
        }
    }

    void generarReporte() override {
        cout << "Reporte [" << getNombreClase() << "]: El PH actual es " << fixed << setprecision(1) << nivelPH << " pH" << endl;
    }
};

class SensorTemperatura : public SensorGlobal, public Alerta, public Reportable {
private:
    float grados;

public:
    SensorTemperatura(int idSensor, string ubiSensor, float tempInicial) : SensorGlobal(idSensor, ubiSensor) {
        setGrados(tempInicial);
    }

    void setGrados(float nuevosGrados) {
        grados = nuevosGrados;
    }

    float getGrados() const {
        if (grados < -10.0f || grados > 100.0f) {
            throw SensorMalfunctioningException("FALLA DE SENSOR: Temperatura imposible detectada (-10 a 100 C).");
        }
        return grados;
    }

    void simularNuevaLectura() override {
        int probabilidadFalla = rand() % 10;
        if (probabilidadFalla == 0) {
            grados = -25.0f;
        }
        else {
            grados = 18.0f + (rand() % 215) / 10.0f;
        }
    }

    string getNombreClase() const override { return "SensorTemperatura"; }
    string getModeloHardware() const override { return "Termistor Sumergible DS18B20"; }
    string getUnidad() const override { return "C"; }
    string getRangoNormal() const override { return "10.0 - 35.0 C"; }

    int getPorcentajeBarra() const override {
        if (grados < 0.0f) return 0;
        if (grados > 50.0f) return 100;
        return static_cast<int>((grados / 50.0f) * 100.0f);
    }

    float leerDatos() override {
        cout << "Midiendo los grados centigrados del agua..." << endl;
        return grados;
    }

    void generarAlerta() override {
        float tempValida = getGrados();
        if (tempValida > 35.0f) {
            throw AlertaAguaException("ALERTA: Temperatura demasiado alta.");
        }
    }

    void generarReporte() override {
        cout << "Reporte [" << getNombreClase() << "]: La temperatura es de " << fixed << setprecision(1) << grados << " grados." << endl;
    }
};

// --- ESTACION DE MONITOREO ---
class EstacionMonitoreo {
private:
    string nombreEstacion;
    vector<SensorGlobal*> listaSensores;

    string obtenerHoraActual() {
        time_t ahora = time(0);
        tm tiempoLocal;
        localtime_s(&tiempoLocal, &ahora);
        char buffer[80];
        strftime(buffer, 80, "%d/%m/%Y %H:%M:%S", &tiempoLocal);
        return string(buffer);
    }

    void guardarEnBitacora(int idSensor, string ubicacion, string tipoEvento, string detalle) {
        ofstream bitacora("bitacora_alertas.txt", ios::app);
        if (bitacora.is_open()) {
            bitacora << "[" << obtenerHoraActual() << "] [" << tipoEvento << "] Sensor ID: " << idSensor
                << " | Ubicacion: " << ubicacion
                << " | Detalle: " << detalle << endl;
            bitacora.close();
        }
    }

public:
    EstacionMonitoreo(string nombre) {
        nombreEstacion = nombre;
    }

    ~EstacionMonitoreo() {
        for (SensorGlobal* sensor : listaSensores) {
            delete sensor;
        }
        listaSensores.clear();
    }

    void agregarSensor(SensorGlobal* nuevoSensor, bool silencioso = false) {
        if (nuevoSensor != nullptr) {
            listaSensores.push_back(nuevoSensor);
            if (!silencioso) {
                cout << "[OK] " << nuevoSensor->getNombreClase() << " agregado correctamente a la red." << endl;
            }
            generarDashboardHTML(false); // Sincroniza el archivo HTML automaticamente
        }
    }

    void simularCicloMuestreo() {
        cout << "\n[SIMULACION] Actualizando lecturas aleatorias en todos los sensores..." << endl;
        for (SensorGlobal* sensor : listaSensores) {
            sensor->simularNuevaLectura();
        }
        cout << "[OK] Nuevos valores generados." << endl;
        generarDashboardHTML(false); // Actualiza el HTML en vivo sin abrir otra pestana
    }

    void realizarLecturas() {
        cout << "\n==========================================" << endl;
        cout << "   INICIANDO MONITOREO: " << nombreEstacion << endl;
        cout << "   Fecha/Hora: " << obtenerHoraActual() << endl;
        cout << "==========================================" << endl;

        if (listaSensores.empty()) {
            cout << "No hay sensores registrados en la estacion." << endl;
            return;
        }

        for (size_t i = 0; i < listaSensores.size(); i++) {
            cout << "Clase: " << listaSensores[i]->getNombreClase() << " | ";
            listaSensores[i]->mostrarDatosGenerales();
            listaSensores[i]->leerDatos();

            Alerta* sensorAlerta = dynamic_cast<Alerta*>(listaSensores[i]);
            Reportable* sensorReporte = dynamic_cast<Reportable*>(listaSensores[i]);

            if (sensorReporte != nullptr) {
                sensorReporte->generarReporte();
            }

            if (sensorAlerta != nullptr) {
                try {
                    sensorAlerta->generarAlerta();
                    cout << "[OK] Parametros normales." << endl;
                }
                catch (AlertaAguaException& e) {
                    cout << ">> " << e.mensaje << " <<" << endl;
                    guardarEnBitacora(listaSensores[i]->getId(), listaSensores[i]->getUbicacion(), "ALERTA_AGUA", e.mensaje);
                }
                catch (SensorMalfunctioningException& e) {
                    cout << ">> [ERROR CRITICO] " << e.mensaje << " <<" << endl;
                    guardarEnBitacora(listaSensores[i]->getId(), listaSensores[i]->getUbicacion(), "FALLA_SENSOR", e.mensaje);
                }
            }
            cout << "------------------------------------------" << endl;
        }
    }

    void mostrarBitacora() {
        cout << "\n--- HISTORIAL DE BITACORA (bitacora_alertas.txt) ---" << endl;
        ifstream bitacora("bitacora_alertas.txt");
        if (!bitacora.is_open()) {
            cout << "Aun no existen alertas registradas en la bitacora." << endl;
            return;
        }
        string linea;
        bool hayLineas = false;
        while (getline(bitacora, linea)) {
            cout << linea << endl;
            hayLineas = true;
        }
        if (!hayLineas) {
            cout << "La bitacora esta vacia." << endl;
        }
        bitacora.close();
    }

    void generarDashboardHTML(bool abrirNavegador = true) {
        ofstream archivo("dashboard.html");
        if (!archivo.is_open()) {
            cout << "[ERROR] No se pudo crear el archivo dashboard.html" << endl;
            return;
        }

        int totalSensores = static_cast<int>(listaSensores.size());
        int totalNormales = 0;
        int totalAlertasAgua = 0;
        int totalFallasHardware = 0;
        string fechaReporte = obtenerHoraActual();

        for (SensorGlobal* sensor : listaSensores) {
            Alerta* sAlerta = dynamic_cast<Alerta*>(sensor);
            if (sAlerta != nullptr) {
                try {
                    sAlerta->generarAlerta();
                    totalNormales++;
                }
                catch (AlertaAguaException&) {
                    totalAlertasAgua++;
                }
                catch (SensorMalfunctioningException&) {
                    totalFallasHardware++;
                }
            }
        }

        archivo << R"(<!DOCTYPE html>
<html lang="es">
<head>
    <meta charset="UTF-8">
    <meta http-equiv="refresh" content="3">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>SCADA ODS 6 - Monitoreo Hidrico</title>
    <style>
        :root {
            --bg: #090d16;
            --surface: #111827;
            --surface-2: #1f2937;
            --border: #2d3748;
            --text: #f9fafb;
            --muted: #9ca3af;
            --accent: #38bdf8;
            --ok: #10b981;
            --warn: #f59e0b;
            --crit: #ef4444;
        }
        * { box-sizing: border-box; margin: 0; padding: 0; font-family: 'Segoe UI', system-ui, -apple-system, sans-serif; }
        body {
            background: radial-gradient(circle at top right, #0f172a, var(--bg));
            color: var(--text); padding: 2rem 1.5rem; min-height: 100vh;
        }
        .container { max-width: 1220px; margin: 0 auto; }
        
        /* TOPBAR */
        .topbar {
            background: var(--surface); border: 1px solid var(--border);
            border-radius: 16px; padding: 1.5rem 2rem; margin-bottom: 1.8rem;
            display: flex; justify-content: space-between; align-items: center;
            flex-wrap: wrap; gap: 1rem; box-shadow: 0 10px 25px rgba(0,0,0,0.4);
        }
        .brand { display: flex; align-items: center; gap: 1rem; }
        .pulse-dot {
            width: 12px; height: 12px; background: var(--ok); border-radius: 50%;
            box-shadow: 0 0 12px var(--ok);
        }
        .brand h1 { font-size: 1.65rem; letter-spacing: -0.02em; }
        .brand p { color: var(--muted); font-size: 0.88rem; margin-top: 0.2rem; }
        .badges { display: flex; gap: 0.75rem; align-items: center; flex-wrap: wrap; }
        .badge {
            padding: 0.45rem 0.95rem; border-radius: 999px; font-size: 0.8rem; font-weight: 600;
            background: rgba(56, 189, 248, 0.12); color: var(--accent); border: 1px solid rgba(56, 189, 248, 0.35);
        }
        .badge-time {
            background: var(--surface-2); color: var(--muted); border: 1px solid var(--border);
            padding: 0.45rem 0.95rem; border-radius: 999px; font-size: 0.8rem;
        }

        /* KPI ROW */
        .kpis {
            display: grid; grid-template-columns: repeat(auto-fit, minmax(210px, 1fr));
            gap: 1.2rem; margin-bottom: 2rem;
        }
        .kpi {
            background: var(--surface); border: 1px solid var(--border);
            border-radius: 14px; padding: 1.3rem 1.5rem; position: relative; overflow: hidden;
        }
        .kpi::before {
            content: ""; position: absolute; top: 0; left: 0; width: 4px; height: 100%;
            background: var(--accent);
        }
        .kpi.ok::before { background: var(--ok); }
        .kpi.warn::before { background: var(--warn); }
        .kpi.crit::before { background: var(--crit); }
        .kpi-label { color: var(--muted); font-size: 0.78rem; text-transform: uppercase; letter-spacing: 0.06em; font-weight: 600; }
        .kpi-val { font-size: 2.3rem; font-weight: 800; margin-top: 0.35rem; }

        /* SECTION TITLE */
        .section-title {
            font-size: 1.1rem; font-weight: 700; color: var(--text);
            margin-bottom: 1.2rem; display: flex; align-items: center; gap: 0.6rem;
        }
        .section-title span { color: var(--muted); font-weight: 400; font-size: 0.88rem; }

        /* SENSOR CARDS */
        .grid {
            display: grid; grid-template-columns: repeat(auto-fit, minmax(340px, 1fr));
            gap: 1.5rem; margin-bottom: 2.5rem;
        }
        .card {
            background: var(--surface); border: 1px solid var(--border);
            border-radius: 16px; padding: 1.5rem; display: flex; flex-direction: column;
            justify-content: space-between; box-shadow: 0 8px 20px rgba(0,0,0,0.3);
        }
        .card.warn { border-color: rgba(245, 158, 11, 0.6); }
        .card.crit { border-color: rgba(239, 68, 68, 0.75); box-shadow: 0 0 25px rgba(239, 68, 68, 0.14); }
        
        .card-top { display: flex; justify-content: space-between; align-items: center; gap: 0.5rem; margin-bottom: 1rem; }
        .node-tag {
            font-family: 'Consolas', monospace; font-size: 0.75rem; font-weight: 700;
            color: var(--accent); background: rgba(56, 189, 248, 0.1);
            padding: 0.25rem 0.55rem; border-radius: 6px;
        }
        .status-pill {
            padding: 0.28rem 0.75rem; border-radius: 999px; font-size: 0.72rem;
            font-weight: 700; letter-spacing: 0.03em; white-space: nowrap;
        }
        .status-pill.ok { background: rgba(16, 185, 129, 0.15); color: var(--ok); }
        .status-pill.warn { background: rgba(245, 158, 11, 0.18); color: var(--warn); }
        .status-pill.crit { background: rgba(239, 68, 68, 0.2); color: var(--crit); }

        .river-name { font-size: 1.3rem; font-weight: 700; margin-bottom: 0.2rem; }
        .hw-model { color: var(--muted); font-size: 0.84rem; margin-bottom: 1.1rem; }

        .telemetry-panel {
            background: #0b1120; border: 1px solid #1e293b; border-radius: 12px;
            padding: 1rem 1.2rem; margin-bottom: 1.1rem;
        }
        .telemetry-row { display: flex; justify-content: space-between; align-items: baseline; margin-bottom: 0.65rem; }
        .reading { font-size: 2.2rem; font-weight: 800; letter-spacing: -0.02em; }
        .unit { font-size: 1rem; color: var(--muted); margin-left: 0.25rem; font-weight: 600; }
        .bar-track { background: #1e293b; height: 9px; border-radius: 999px; overflow: hidden; }
        .bar-fill { height: 100%; border-radius: 999px; }

        .specs { width: 100%; border-collapse: collapse; font-size: 0.82rem; margin-bottom: 1.1rem; }
        .specs td { padding: 0.42rem 0; border-bottom: 1px solid #1f2937; }
        .specs td:first-child { color: var(--muted); }
        .specs td:last-child { text-align: right; font-weight: 600; font-family: 'Consolas', monospace; }

        .diag {
            padding: 0.75rem 0.9rem; border-radius: 10px; font-size: 0.83rem; line-height: 1.4;
        }
        .diag.ok { background: rgba(16, 185, 129, 0.1); color: #6ee7b7; border-left: 3px solid var(--ok); }
        .diag.warn { background: rgba(245, 158, 11, 0.12); color: #fcd34d; border-left: 3px solid var(--warn); }
        .diag.crit { background: rgba(239, 68, 68, 0.14); color: #fca5a5; border-left: 3px solid var(--crit); }

        /* SUMMARY TABLE */
        .table-wrap {
            background: var(--surface); border: 1px solid var(--border);
            border-radius: 16px; overflow-x: auto; padding: 1.2rem;
        }
        table.scada-table { width: 100%; border-collapse: collapse; font-size: 0.88rem; text-align: left; }
        table.scada-table th {
            color: var(--muted); font-size: 0.78rem; text-transform: uppercase; letter-spacing: 0.05em;
            padding: 0.8rem 1rem; border-bottom: 1px solid var(--border);
        }
        table.scada-table td { padding: 0.85rem 1rem; border-bottom: 1px solid #1f2937; }
        table.scada-table tr:last-child td { border-bottom: none; }

        footer {
            margin-top: 2.5rem; text-align: center; color: var(--muted); font-size: 0.83rem;
        }
    </style>
</head>
<body>
<div class="container">
    <div class="topbar">
        <div class="brand">
            <div class="pulse-dot"></div>
            <div>
                <h1>)" << nombreEstacion << R"( &mdash; Consola SCADA</h1>
                <p>Arquitectura Orientada a Objetos en C++ | Auto-actualizacion cada 3s</p>
            </div>
        </div>
        <div class="badges">
            <span class="badge">ODS 6: Agua Limpia y Saneamiento</span>
            <span class="badge-time">Muestreo: )" << fechaReporte << R"(</span>
        </div>
    </div>

    <div class="kpis">
        <div class="kpi">
            <div class="kpi-label">Nodos Conectados</div>
            <div class="kpi-val">)" << totalSensores << R"(</div>
        </div>
        <div class="kpi ok">
            <div class="kpi-label">En Rango Optimo</div>
            <div class="kpi-val" style="color: var(--ok);">)" << totalNormales << R"(</div>
        </div>
        <div class="kpi warn">
            <div class="kpi-label">Alertas Calidad Agua</div>
            <div class="kpi-val" style="color: var(--warn);">)" << totalAlertasAgua << R"(</div>
        </div>
        <div class="kpi crit">
            <div class="kpi-label">Fallas de Hardware</div>
            <div class="kpi-val" style="color: var(--crit);">)" << totalFallasHardware << R"(</div>
        </div>
    </div>

    <div class="section-title">Telemetria por Cuerpo de Agua <span>(Instancias activas en std::vector)</span></div>
    <div class="grid">
)";

        string filasTabla = "";

        for (SensorGlobal* sensor : listaSensores) {
            float valor = sensor->leerDatos();
            ostringstream ssVal;
            ssVal << fixed << setprecision(1) << valor;

            string nivelClase = "ok";
            string pillTexto = "OPTIMO";
            string mensajeDetalle = "Parametro estabilizado dentro de los limites normativos.";
            string barColor = "var(--ok)";
            string accionSugerida = "Monitoreo continuo";

            Alerta* sAlerta = dynamic_cast<Alerta*>(sensor);
            if (sAlerta != nullptr) {
                try {
                    sAlerta->generarAlerta();
                }
                catch (AlertaAguaException& e) {
                    nivelClase = "warn";
                    pillTexto = "ALERTA HIDRICA";
                    mensajeDetalle = e.mensaje;
                    barColor = "var(--warn)";
                    accionSugerida = "Activar protocolo de saneamiento";
                }
                catch (SensorMalfunctioningException& e) {
                    nivelClase = "crit";
                    pillTexto = "FALLA HARDWARE";
                    mensajeDetalle = e.mensaje;
                    barColor = "var(--crit)";
                    accionSugerida = "Enviar tecnico a calibrar sonda";
                }
            }

            archivo << R"(        <div class="card )" << nivelClase << R"(">
            <div>
                <div class="card-top">
                    <span class="node-tag">NODO #)" << sensor->getId() << R"( &bull; )" << sensor->getNombreClase() << R"(</span>
                    <span class="status-pill )" << nivelClase << R"(">)" << pillTexto << R"(</span>
                </div>
                <div class="river-name">)" << sensor->getUbicacion() << R"(</div>
                <div class="hw-model">)" << sensor->getModeloHardware() << R"(</div>

                <div class="telemetry-panel">
                    <div class="telemetry-row">
                        <span style="color: var(--muted); font-size: 0.84rem;">Lectura procesada</span>
                        <div>
                            <span class="reading">)" << ssVal.str() << R"(</span>
                            <span class="unit">)" << sensor->getUnidad() << R"(</span>
                        </div>
                    </div>
                    <div class="bar-track">
                        <div class="bar-fill" style="width: )" << sensor->getPorcentajeBarra() << R"(%; background: )" << barColor << R"(;"></div>
                    </div>
                </div>

                <table class="specs">
                    <tr>
                        <td>Clase POO</td>
                        <td>)" << sensor->getNombreClase() << R"(</td>
                    </tr>
                    <tr>
                        <td>Rango normativo</td>
                        <td>)" << sensor->getRangoNormal() << R"(</td>
                    </tr>
                    <tr>
                        <td>Interfaces</td>
                        <td>Lectura, Alerta, Reportable</td>
                    </tr>
                </table>
            </div>
            <div class="diag )" << nivelClase << R"(">)" << mensajeDetalle << R"(</div>
        </div>
)";

            filasTabla += "<tr>"
                "<td><strong>#" + to_string(sensor->getId()) + "</strong></td>"
                "<td>" + sensor->getUbicacion() + "</td>"
                "<td><code>" + sensor->getNombreClase() + "</code></td>"
                "<td>" + sensor->getModeloHardware() + "</td>"
                "<td><strong>" + ssVal.str() + " " + sensor->getUnidad() + "</strong></td>"
                "<td><span class='status-pill " + nivelClase + "'>" + pillTexto + "</span></td>"
                "<td>" + accionSugerida + "</td>"
                "</tr>\n";
        }

        archivo << R"(    </div>

    <div class="section-title">Matriz Consolidada de Sensores <span>(Resumen operativo)</span></div>
    <div class="table-wrap">
        <table class="scada-table">
            <thead>
                <tr>
                    <th>ID</th>
                    <th>Cuerpo de Agua</th>
                    <th>Clase C++</th>
                    <th>Hardware</th>
                    <th>Lectura</th>
                    <th>Estado</th>
                    <th>Accion Recomendada</th>
                </tr>
            </thead>
            <tbody>
)" << filasTabla << R"(            </tbody>
        </table>
    </div>

    <footer>
        Sistema Integrador POO (Fase 3) &bull; Motor C++ &rarr; Salida HTML5 &bull; Equipo 4 UVM
    </footer>
</div>
</body>
</html>)";

        archivo.close();
        if (abrirNavegador) {
            cout << "\n[OK] Dashboard SCADA generado en 'dashboard.html'. Abriendo navegador..." << endl;
            system("start dashboard.html");
        }
        else {
            cout << "[SYNC] Archivo 'dashboard.html' sincronizado automaticamente." << endl;
        }
    }
};

// --- PROGRAMA PRINCIPAL CON MENU INTERACTIVO ---
int main() {
    srand(static_cast<unsigned int>(time(0)));

    EstacionMonitoreo miEstacion("Central ODS 6");

    // Precargamos 3 cuerpos de agua iniciales en silencio
    miEstacion.agregarSensor(new SensorPH(1, "Rio Yaqui - Norte", 9.5f), true);
    miEstacion.agregarSensor(new SensorTemperatura(2, "Lago de Chapala", 24.0f), true);
    miEstacion.agregarSensor(new SensorPH(3, "Presa Valle de Bravo", 18.2f), true);

    int opcion = 0;
    do {
        cout << "\n==========================================" << endl;
        cout << "   SISTEMA DE MONITOREO DE AGUA (ODS 6)" << endl;
        cout << "==========================================" << endl;
        cout << "1. Agregar nuevo sensor de PH" << endl;
        cout << "2. Agregar nuevo sensor de Temperatura" << endl;
        cout << "3. Ejecutar monitoreo en consola (y guardar bitacora)" << endl;
        cout << "4. Simular nuevas lecturas aleatorias (Random)" << endl;
        cout << "5. Ver bitacora de alertas (.txt)" << endl;
        cout << "6. Abrir Dashboard SCADA en navegador (HTML)" << endl;
        cout << "7. Salir" << endl;

        opcion = leerEnteroSeguro("Elige una opcion: ");

        if (opcion == 1) {
            int id = leerEnteroSeguro("ID del sensor: ");
            string ubi;
            cout << "Ubicacion (ej. Rio Lerma): ";
            getline(cin, ubi);
            float ph = leerFlotanteSeguro("Valor de PH inicial (ej. 7.5): ");
            miEstacion.agregarSensor(new SensorPH(id, ubi, ph));
        }
        else if (opcion == 2) {
            int id = leerEnteroSeguro("ID del sensor: ");
            string ubi;
            cout << "Ubicacion (ej. Laguna de Bacalar): ";
            getline(cin, ubi);
            float temp = leerFlotanteSeguro("Temperatura inicial C (ej. 22.5): ");
            miEstacion.agregarSensor(new SensorTemperatura(id, ubi, temp));
        }
        else if (opcion == 3) {
            miEstacion.realizarLecturas();
        }
        else if (opcion == 4) {
            miEstacion.simularCicloMuestreo();
        }
        else if (opcion == 5) {
            miEstacion.mostrarBitacora();
        }
        else if (opcion == 6) {
            miEstacion.generarDashboardHTML(true);
        }
        else if (opcion == 7) {
            cout << "Cerrando sistema y liberando memoria..." << endl;
        }
        else {
            cout << "[ERROR] Opcion fuera de rango (1-7), intenta de nuevo." << endl;
        }

    } while (opcion != 7);

    return 0;
}