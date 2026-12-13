#include <iostream>
#include <string>
#include <vector>
#include <limits>

class Computadora {
private:
    std::string codigo;
    std::string marca;
    int memoriaRAM;
    bool disponible;
    bool danada;

public:
    Computadora(const std::string& codigoInicial, const std::string& marcaInicial, int ramInicial) {
        codigo = codigoInicial;
        marca = marcaInicial;
        if (ramInicial > 0) {
            memoriaRAM = ramInicial;
        }
        else {
            memoriaRAM = 4;
            std::cout << "Aviso: la RAM debe ser mayor que 0. Se asignaron 4 GB por defecto.\n";
        }
        disponible = true;
        danada = false;
    }

    std::string getCodigo() const {
        return codigo;
    }

    std::string getMarca() const {
        return marca;
    }

    int getMemoriaRAM() const {
        return memoriaRAM;
    }

    bool isDisponible() const {
        return disponible;
    }

    bool isDanada() const {
        return danada;
    }

    void setCodigo(const std::string& nuevoCodigo) {
        codigo = nuevoCodigo;
    }

    void setMarca(const std::string& nuevaMarca) {
        marca = nuevaMarca;
    }

    void setMemoriaRAM(int nuevaRAM) {
        if (nuevaRAM > 0) {
            memoriaRAM = nuevaRAM;
            std::cout << "Memoria RAM actualizada correctamente a " << memoriaRAM << " GB.\n";
        }
        else {
            std::cout << "Error: la memoria RAM debe ser mayor que cero. No se aplico el cambio.\n";
        }
    }

    void asignar() {
        if (danada) {
            std::cout << "No se puede asignar el equipo [" << codigo << "] porque esta danado.\n";
        }
        else if (!disponible) {
            std::cout << "No se puede asignar el equipo [" << codigo << "] porque ya esta ocupado.\n";
        }
        else {
            disponible = false;
            std::cout << "Equipo [" << codigo << "] asignado correctamente.\n";
        }
    }

    void liberar() {
        if (!disponible) {
            disponible = true;
            std::cout << "Equipo [" << codigo << "] liberado y ahora esta disponible.\n";
        }
        else {
            std::cout << "No se puede liberar el equipo [" << codigo << "] porque ya estaba disponible.\n";
        }
    }

    void reportarDano() {
        if (danada) {
            std::cout << "El equipo [" << codigo << "] ya estaba reportado como danado.\n";
        }
        else {
            danada = true;
            disponible = false;
            std::cout << "Dano reportado en el equipo [" << codigo << "]. Quedo no disponible.\n";
        }
    }

    void reparar() {
        if (!danada) {
            std::cout << "No es necesario reparar el equipo [" << codigo << "], no esta danado.\n";
        }
        else {
            danada = false;
            disponible = true;
            std::cout << "Equipo [" << codigo << "] reparado y listo para usarse.\n";
        }
    }

    void mostrarInformacion() const {
        std::string estadoUso = disponible ? "Disponible" : "Ocupado";
        std::string estadoFisico = danada ? "Danada" : "Sin danos";
        std::cout << "Codigo: " << codigo
            << " | Marca: " << marca
            << " | RAM: " << memoriaRAM << " GB"
            << " | Uso: " << estadoUso
            << " | Estado: " << estadoFisico << "\n";
    }
};

static void limpiarEntrada() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int leerEnteroValidado(const std::string& mensaje, int minimo) {
    int valor = 0;
    while (true) {
        std::cout << mensaje;
        if (std::cin >> valor && valor >= minimo) {
            limpiarEntrada();
            return valor;
        }
        std::cout << "Entrada invalida. Ingresa un numero entero mayor o igual a " << minimo << ".\n";
        limpiarEntrada();
    }
}

static std::string leerTextoNoVacio(const std::string& mensaje) {
    std::string texto;
    while (true) {
        std::cout << mensaje;
        std::getline(std::cin, texto);
        if (!texto.empty()) {
            return texto;
        }
        std::cout << "Este campo no puede quedar vacio.\n";
    }
}

int main() {
    std::vector<Computadora> laboratorio;

    std::cout << "=== LABORATORIO DE INFORMATICA - CENTRO EDUCATIVO LOS SABIOS ===\n";
    int cantidadInicial = leerEnteroValidado("Cuantas computadoras deseas registrar inicialmente (minimo 3)? ", 3);

    for (int i = 0; i < cantidadInicial; ++i) {
        std::cout << "\n--- Registro de computadora #" << (i + 1) << " ---\n";
        std::string codigo = leerTextoNoVacio("Codigo del equipo: ");
        std::string marca = leerTextoNoVacio("Marca del equipo: ");
        int ram = leerEnteroValidado("Memoria RAM (GB, mayor que 0): ", 1);

        Computadora nuevaPC(codigo, marca, ram);
        laboratorio.push_back(nuevaPC);
    }

    int opcion = 0;
    do {
        std::cout << "\n================ MENU PRINCIPAL ================\n";
        std::cout << "1. Asignar un equipo\n";
        std::cout << "2. Liberar un equipo\n";
        std::cout << "3. Reportar dano de un equipo\n";
        std::cout << "4. Reparar un equipo\n";
        std::cout << "5. Actualizar memoria RAM de un equipo\n";
        std::cout << "6. Mostrar todos los equipos\n";
        std::cout << "7. Salir\n";
        opcion = leerEnteroValidado("Elige una opcion (1-7): ", 1);

        if (opcion >= 1 && opcion <= 5) {
            if (laboratorio.empty()) {
                std::cout << "No hay computadoras registradas.\n";
                continue;
            }

            std::cout << "\nEquipos registrados:\n";
            for (size_t i = 0; i < laboratorio.size(); ++i) {
                std::cout << (i + 1) << ". " << laboratorio[i].getCodigo()
                    << " (" << laboratorio[i].getMarca() << ")\n";
            }

            int indice = leerEnteroValidado("Selecciona el numero de equipo: ", 1);
            if (static_cast<size_t>(indice) > laboratorio.size()) {
                std::cout << "Numero de equipo fuera de rango. Intenta de nuevo.\n";
                continue;
            }

            Computadora& equipoSeleccionado = laboratorio[static_cast<size_t>(indice) - 1];

            if (opcion == 1) {
                equipoSeleccionado.asignar();
            }
            else if (opcion == 2) {
                equipoSeleccionado.liberar();
            }
            else if (opcion == 3) {
                equipoSeleccionado.reportarDano();
            }
            else if (opcion == 4) {
                equipoSeleccionado.reparar();
            }
            else if (opcion == 5) {
                int nuevaRAM = leerEnteroValidado("Nueva memoria RAM (GB, mayor que 0): ", 1);
                equipoSeleccionado.setMemoriaRAM(nuevaRAM);
            }
        }
        else if (opcion == 6) {
            std::cout << "\n--- Inventario completo del laboratorio ---\n";
            for (size_t i = 0; i < laboratorio.size(); ++i) {
                std::cout << (i + 1) << ") ";
                laboratorio[i].mostrarInformacion();
            }
        }
        else if (opcion == 7) {
            std::cout << "Saliendo del sistema del laboratorio. Hasta pronto!\n";
        }
        else {
            std::cout << "Opcion no valida. Selecciona un numero entre 1 y 7.\n";
        }
    } while (opcion != 7);

    return 0;
}