#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <iomanip>
#include "Exceptii.h"

struct ServiciuMedical {
    std::string denumire;
    double      pret;
};

class Factura {
private:
    int         id;
    int         idPacient;
    int         idProgramare;
    std::string dataEmitere;
    std::vector<ServiciuMedical> servicii;
    bool        platita;

public:
    Factura(int id, int idPacient, int idProgramare, const std::string& dataEmitere)
        : id(id), idPacient(idPacient), idProgramare(idProgramare),
          dataEmitere(dataEmitere), platita(false)
    {
        if (idPacient <= 0)
            throw FacturaInvalidaException("ID pacient invalid pentru factura");
    }

    void adaugaServiciu(const std::string& denumire, double pret) {
        if (pret < 0)
            throw FacturaInvalidaException("Pretul unui serviciu nu poate fi negativ");
        servicii.push_back({denumire, pret});
    }

    double calculeazaTotal() const {
        double total = 0.0;
        for (const auto& s : servicii) total += s.pret;
        return total;
    }

    void marcheazaPlatita() {
        if (servicii.empty())
            throw FacturaInvalidaException("Factura fara servicii nu poate fi platita");
        platita = true;
    }

    void afiseaza() const {
        std::cout << std::string(40, '-') << "\n"
                  << "  FACTURA #" << id << "\n"
                  << "  Pacient ID    : " << idPacient << "\n"
                  << "  Programare ID : " << idProgramare << "\n"
                  << "  Data emitere  : " << dataEmitere << "\n"
                  << "  Servicii:\n";
        for (const auto& s : servicii)
            std::cout << "    - " << std::left << std::setw(25) << s.denumire
                      << " " << std::fixed << std::setprecision(2) << s.pret << " RON\n";
        std::cout << std::string(40, '-') << "\n"
                  << "  TOTAL         : " << std::fixed << std::setprecision(2)
                  << calculeazaTotal() << " RON\n"
                  << "  Status plata  : " << (platita ? "PLATITA" : "NEPLATITA") << "\n"
                  << std::string(40, '-') << "\n";
    }

    int    getId()              const { return id; }
    int    getIdPacient()       const { return idPacient; }
    int    getIdProgramare()    const { return idProgramare; }
    std::string getDataEmitere()const { return dataEmitere; }
    bool   estePlatita()        const { return platita; }
    const std::vector<ServiciuMedical>& getServicii() const { return servicii; }
};
