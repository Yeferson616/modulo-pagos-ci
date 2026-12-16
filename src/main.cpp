#include <iostream>
#include <string>
#include <limits>
#include <cmath>
#include <memory>
using namespace std;

constexpr double MONTO_MAXIMO = 1000000.0;

// 1. INTERFAZ BASE (PRODUCTO ABSTRACTO) CON VALIDACION Y FOLIO CENTRALIZADOS
class MetodoPago {
protected:
    bool validarMontoBase(double monto, const string& nombreMetodo) const {
        if (monto <= 0) {
            cout << "[Error] El monto en " << nombreMetodo << " debe ser mayor a RD$0." << endl;
            return false;
        }
        if (monto > MONTO_MAXIMO) {
            cout << "[Error] El monto excede el limite permitido de RD$" << MONTO_MAXIMO
                 << " en " << nombreMetodo << "." << endl;
            return false;
        }
        return true;
    }

    string generarFolio(const string& prefijo, double monto) const {
        long long centavos = static_cast<long long>(llround(monto * 100.0));
        return prefijo + "-" + to_string(centavos);
    }

public:
    virtual ~MetodoPago() {}
    virtual bool procesarCobro(double monto, string& folio) = 0;
};

// 2. CLASES CONCRETAS (PRODUCTOS CONCRETOS)
class PagoConTarjeta : public MetodoPago {
public:
    bool procesarCobro(double monto, string& folio) override {
        if (!validarMontoBase(monto, "Tarjeta")) {
            return false;
        }
        folio = generarFolio("TARJ", monto);
        cout << "-> Verificando fondos en terminal..." << endl;
        cout << "-> Pago de RD$" << monto << " aprobado exitosamente con Tarjeta. Folio: " << folio << endl;
        return true;
    }
};

class PagoConTransferencia : public MetodoPago {
public:
    bool procesarCobro(double monto, string& folio) override {
        if (!validarMontoBase(monto, "Transferencia")) {
            return false;
        }
        folio = generarFolio("TRANS", monto);
        cout << "-> Validando referencia bancaria..." << endl;
        cout << "-> Pago de RD$" << monto << " registrado mediante Transferencia. Folio: " << folio << endl;
        return true;
    }
};

// 3. FABRICA ABSTRACTA (FACTORY METHOD)
class FabricaDePagos {
public:
    virtual unique_ptr<MetodoPago> crearPago() = 0;
    virtual ~FabricaDePagos() {}
};

// 4. FABRICAS CONCRETAS
class FabricaPagoTarjeta : public FabricaDePagos {
public:
    unique_ptr<MetodoPago> crearPago() override {
        return make_unique<PagoConTarjeta>();
    }
};

class FabricaPagoTransferencia : public FabricaDePagos {
public:
    unique_ptr<MetodoPago> crearPago() override {
        return make_unique<PagoConTransferencia>();
    }
};

// Helper para limpiar entrada si escriben letras en vez de numeros
bool leerEntero(int& valor) {
    if (cin >> valor) {
        return true;
    }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

bool leerMonto(double& valor) {
    if (cin >> valor) {
        return true;
    }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

// --- PRUEBAS UNITARIAS Y DE INTEGRACION (UNIDAD III / CI) ---
bool ejecutarPruebasAutomaticas() {
    bool todoOk = true;
    string folio;

    cout << "\n=== EJECUTANDO PRUEBAS UNITARIAS Y DE INTEGRACION ===" << endl;

    PagoConTarjeta tarjeta;
    bool r1 = tarjeta.procesarCobro(2000, folio);
    cout << "[CP-01 Tarjeta valida 2000] " << (r1 ? "PASS" : "FAIL") << endl;
    if (!r1) todoOk = false;

    PagoConTransferencia transf;
    bool r2 = transf.procesarCobro(1500, folio);
    cout << "[CP-02 Transferencia valida 1500] " << (r2 ? "PASS" : "FAIL") << endl;
    if (!r2) todoOk = false;

    bool r3a = tarjeta.procesarCobro(0, folio);
    bool r3b = transf.procesarCobro(-500, folio);
    bool r3 = (!r3a && !r3b);
    cout << "[CP-03 Montos invalidos 0 y -500] " << (r3 ? "PASS" : "FAIL") << endl;
    if (!r3) todoOk = false;

    bool r4 = transf.procesarCobro(0.01, folio);
    cout << "[CP-04 Monto minimo 0.01] " << (r4 ? "PASS" : "FAIL") << endl;
    if (!r4) todoOk = false;

    bool r5 = !tarjeta.procesarCobro(MONTO_MAXIMO + 1.0, folio);
    cout << "[CP-05 Rechazo monto mayor al limite] " << (r5 ? "PASS" : "FAIL") << endl;
    if (!r5) todoOk = false;

    auto fab = make_unique<FabricaPagoTarjeta>();
    auto p = fab->crearPago();
    bool r6 = p->procesarCobro(1000, folio);
    cout << "[CP-06 Integracion FabricaTarjeta + Pago] " << (r6 ? "PASS" : "FAIL") << endl;
    if (!r6) todoOk = false;

    cout << "====================================================\n" << endl;
    return todoOk;
}

// 5. PROGRAMA PRINCIPAL (CLIENTE)
int main(int argc, char* argv[]) {
    if (argc > 1 && string(argv[1]) == "--test") {
        return ejecutarPruebasAutomaticas() ? 0 : 1;
    }

    cout << "===========================================" << endl;
    cout << " MODULO DE PAGOS - SISTEMA COMERCIAL " << endl;
    cout << "===========================================" << endl;
    cout << "1. Tarjeta de Credito/Debito" << endl;
    cout << "2. Transferencia Bancaria" << endl;
    cout << "3. Ejecutar suite de pruebas (Unidad III)" << endl;
    cout << "Opcion: ";

    int opcion;
    if (!leerEntero(opcion)) {
        cout << "[Error] Debe ingresar un numero valido." << endl;
        return 0;
    }

    if (opcion == 3) {
        ejecutarPruebasAutomaticas();
        return 0;
    }

    if (opcion != 1 && opcion != 2) {
        cout << "[Error] Opcion de pago invalida." << endl;
        return 0;
    }

    double monto;
    cout << "Ingrese el monto a pagar (RD$): ";
    if (!leerMonto(monto)) {
        cout << "[Error] Monto no valido (ingrese un numero)." << endl;
        return 0;
    }

    cout << "-------------------------------------------" << endl;
    unique_ptr<FabricaDePagos> fabrica;
    if (opcion == 1) {
        fabrica = make_unique<FabricaPagoTarjeta>();
    } else {
        fabrica = make_unique<FabricaPagoTransferencia>();
    }

    auto pago = fabrica->crearPago();
    string folio;
    bool exito = pago->procesarCobro(monto, folio);
    if (exito) {
        cout << "Estado final: Transaccion completada (Folio: " << folio << ")." << endl;
    } else {
        cout << "Estado final: Transaccion rechazada." << endl;
    }

    return 0;
}