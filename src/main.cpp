#include <iostream>
#include <memory>
#include <limits>
#include <string>
#include <cstdlib>

constexpr double MONTO_MAXIMO = 1000000.0;

class MetodoPago {
public:
    virtual ~MetodoPago() = default;
    virtual bool procesarPago(double monto, std::string& comprobante) const = 0;
    virtual std::string nombre() const = 0;
};

class PagoConTarjeta : public MetodoPago {
public:
    bool procesarPago(double monto, std::string& comprobante) const override {
        comprobante = "TARJ-" + std::to_string(static_cast<long long>(monto * 100));
        std::cout << "[Tarjeta] Cobro aprobado por RD$ " << monto
                  << " | Folio: " << comprobante << "\n";
        return true;
    }

    std::string nombre() const override {
        return "Tarjeta";
    }
};

class PagoConTransferencia : public MetodoPago {
public:
    bool procesarPago(double monto, std::string& comprobante) const override {
        comprobante = "TRANS-" + std::to_string(static_cast<long long>(monto * 100));
        std::cout << "[Transferencia] Validacion registrada por RD$ " << monto
                  << " | Folio: " << comprobante << "\n";
        return true;
    }

    std::string nombre() const override {
        return "Transferencia";
    }
};

class FabricaPago {
public:
    virtual ~FabricaPago() = default;
    virtual std::unique_ptr<MetodoPago> crearMetodoPago() const = 0;
};

class FabricaTarjeta : public FabricaPago {
public:
    std::unique_ptr<MetodoPago> crearMetodoPago() const override {
        return std::make_unique<PagoConTarjeta>();
    }
};

class FabricaTransferencia : public FabricaPago {
public:
    std::unique_ptr<MetodoPago> crearMetodoPago() const override {
        return std::make_unique<PagoConTransferencia>();
    }
};

bool esMontoValido(double monto) {
    return monto > 0.0 && monto <= MONTO_MAXIMO;
}

std::unique_ptr<FabricaPago> obtenerFabrica(int opcion) {
    if (opcion == 1) {
        return std::make_unique<FabricaTarjeta>();
    }
    if (opcion == 2) {
        return std::make_unique<FabricaTransferencia>();
    }
    return nullptr;
}

bool ejecutarValidacion(int opcion, double monto) {
    if (!esMontoValido(monto)) {
        std::cout << "Monto invalido o fuera del limite permitido (max RD$ "
                  << MONTO_MAXIMO << ").\n";
        return false;
    }

    auto fabrica = obtenerFabrica(opcion);
    if (!fabrica) {
        std::cout << "Metodo de pago no valido.\n";
        return false;
    }

    auto metodo = fabrica->crearMetodoPago();
    std::string comprobante;
    return metodo->procesarPago(monto, comprobante);
}

int ejecutarPruebasCI() {
    int fallos = 0;

    // CP-01: Tarjeta con monto valido
    if (!ejecutarValidacion(1, 1500.0)) {
        std::cerr << "Fallo en CP-01\n";
        ++fallos;
    }

    // CP-02: Transferencia con monto valido
    if (!ejecutarValidacion(2, 25000.0)) {
        std::cerr << "Fallo en CP-02\n";
        ++fallos;
    }

    // CP-03: Monto cero o negativo debe rechazarse
    if (ejecutarValidacion(1, -10.0)) {
        std::cerr << "Fallo en CP-03\n";
        ++fallos;
    }

    // CP-04: Monto superior al limite maximo debe rechazarse
    if (ejecutarValidacion(2, MONTO_MAXIMO + 1.0)) {
        std::cerr << "Fallo en CP-04\n";
        ++fallos;
    }

    // CP-05: Metodo de pago inexistente debe rechazarse
    if (ejecutarValidacion(9, 500.0)) {
        std::cerr << "Fallo en CP-05\n";
        ++fallos;
    }

    if (fallos == 0) {
        std::cout << "Todas las pruebas CI pasaron correctamente.\n";
        return 0;
    }

    return 1;
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--test") {
        return ejecutarPruebasCI();
    }

    int opcion = 0;
    double monto = 0.0;

    std::cout << "=== MODULO DE PAGOS ===\n";
    std::cout << "1. Tarjeta\n";
    std::cout << "2. Transferencia\n";
    std::cout << "Seleccione metodo: ";

    if (!(std::cin >> opcion)) {
        std::cout << "Entrada invalida.\n";
        return 1;
    }

    std::cout << "Ingrese monto: ";
    if (!(std::cin >> monto)) {
        std::cout << "Monto invalido.\n";
        return 1;
    }

    return ejecutarValidacion(opcion, monto) ? 0 : 1;
}