#pragma once
#include <vector>
#include <memory>
#include <algorithm>
#include "Pacient.h"
#include "Angajat.h"
#include "Programare.h"
#include "Factura.h"
#include "Logger.h"
#include "Exceptii.h"
#include "CSVManager.h"

class SpitalManager {
private:
    std::vector<Pacient>                   pacienti;
    std::vector<std::shared_ptr<Angajat>>  angajati;
    std::vector<Programare>                programari;
    std::vector<Factura>                   facturi;

    int nextIdPacient    = 1;
    int nextIdAngajat    = 1;
    int nextIdProgramare = 1;
    int nextIdFactura    = 1;

    // ---- helpers ----
    Pacient* gasestePacient(int id) {
        for (auto& p : pacienti)
            if (p.getId() == id) return &p;
        return nullptr;
    }

    Angajat* gasesteAngajat(int id) {
        for (auto& a : angajati)
            if (a->getId() == id) return a.get();
        return nullptr;
    }

public:
    // ================================================================
    //  PACIENTI
    // ================================================================
    void adaugaPacient(const std::string& nume, const std::string& prenume,
                       const std::string& cnp, int varsta) {
        pacienti.emplace_back(nextIdPacient++, nume, prenume, cnp, varsta);
        Logger::info("Pacient adaugat: " + nume + " " + prenume);
    }

    void listeazaPacienti() const {
        if (pacienti.empty()) { std::cout << "  Nu exista pacienti.\n"; return; }
        for (const auto& p : pacienti) { p.afiseaza(); std::cout << "\n"; }
    }

    // ================================================================
    //  ANGAJATI
    // ================================================================
    void adaugaMedic(const std::string& nume, const std::string& prenume,
                     double salariu, const std::string& spec, int aniExp) {
        angajati.push_back(std::make_shared<Medic>(
            nextIdAngajat++, nume, prenume, salariu, spec, aniExp));
        Logger::info("Medic adaugat: Dr. " + nume + " " + prenume + " (" + spec + ")");
    }

    void adaugaAsistent(const std::string& nume, const std::string& prenume,
                        double salariu, const std::string& sectie) {
        angajati.push_back(std::make_shared<Asistent>(
            nextIdAngajat++, nume, prenume, salariu, sectie));
        Logger::info("Asistent adaugat: " + nume + " " + prenume);
    }

    void listeazaAngajati() const {
        if (angajati.empty()) { std::cout << "  Nu exista angajati.\n"; return; }
        for (const auto& a : angajati) { a->afiseaza(); std::cout << "\n"; }
    }

    // Polimorfism: calcul cost servicii pentru toti angajatii
    void afiseazaCosturiServicii() const {
        std::cout << "\n  === Costuri servicii (polimorfism) ===\n";
        for (const auto& a : angajati)
            std::cout << "  " << std::left << std::setw(25) << a->getNume()
                      << " [" << a->getRol() << "] -> "
                      << std::fixed << std::setprecision(2)
                      << a->calculeazaCostServicii() << " RON\n";
    }

    // ================================================================
    //  PROGRAMARI
    // ================================================================
    void adaugaProgramare(int idPacient, int idMedic,
                          const std::string& data, const std::string& ora,
                          const std::string& motiv) {
        if (!gasestePacient(idPacient))
            throw PacientNegasitException("ID " + std::to_string(idPacient));
        if (!gasesteAngajat(idMedic))
            throw MedicNegasitException("ID " + std::to_string(idMedic));

        programari.emplace_back(nextIdProgramare++, idPacient, idMedic, data, ora, motiv);
        Logger::info("Programare creata: Pacient#" + std::to_string(idPacient) +
                     " -> Medic#" + std::to_string(idMedic) + " la " + data + " " + ora);
    }

    void listeazaProgramari() const {
        if (programari.empty()) { std::cout << "  Nu exista programari.\n"; return; }
        for (const auto& p : programari) { p.afiseaza(); std::cout << "\n"; }
    }

    void schimbaStatusProgramare(int id, int optiune) {
        for (auto& p : programari) {
            if (p.getId() == id) {
                if (optiune == 1) p.confirm();
                else if (optiune == 2) p.anuleaza();
                else if (optiune == 3) p.finalizeaza();
                Logger::info("Status programare #" + std::to_string(id) +
                             " -> " + Programare::statusToString(p.getStatus()));
                return;
            }
        }
        throw ProgramareInvalidaException("Programare cu ID " + std::to_string(id) + " negasita");
    }

    // ================================================================
    //  INTERNARI
    // ================================================================
    void interneazaPacient(int idPacient) {
        Pacient* p = gasestePacient(idPacient);
        if (!p) throw PacientNegasitException("ID " + std::to_string(idPacient));
        if (p->esteInternat())
            throw InternareInvalidaException("Pacientul " + p->getNume() + " este deja internat");
        p->seteazaInternat(true);
        Logger::critic("INTERNARE: Pacient " + p->getNume() + " (ID#" + std::to_string(idPacient) + ") internat");
    }

    void externeazaPacient(int idPacient) {
        Pacient* p = gasestePacient(idPacient);
        if (!p) throw PacientNegasitException("ID " + std::to_string(idPacient));
        if (!p->esteInternat())
            throw InternareInvalidaException("Pacientul " + p->getNume() + " nu este internat");
        p->seteazaInternat(false);
        Logger::critic("EXTERNARE: Pacient " + p->getNume() + " (ID#" + std::to_string(idPacient) + ") externat");
    }

    // ================================================================
    //  FACTURI
    // ================================================================
    void emiteFactura(int idPacient, int idProgramare, const std::string& data) {
        if (!gasestePacient(idPacient))
            throw PacientNegasitException("ID " + std::to_string(idPacient));

        Factura f(nextIdFactura++, idPacient, idProgramare, data);

        // Adauga automat servicii in functie de medic
        for (const auto& pr : programari) {
            if (pr.getId() == idProgramare) {
                Angajat* a = gasesteAngajat(pr.getIdMedic());
                if (a) {
                    f.adaugaServiciu("Consultatie " + a->getRol(), a->calculeazaCostServicii());
                }
            }
        }
        f.adaugaServiciu("Taxa administrativa", 30.0);

        Logger::critic("FACTURA emisa: #" + std::to_string(f.getId()) +
                       " pentru Pacient#" + std::to_string(idPacient) +
                       " | Total: " + std::to_string(f.calculeazaTotal()) + " RON");
        facturi.push_back(std::move(f));
    }

    void adaugaServiciuFactura(int idFactura, const std::string& denumire, double pret) {
        for (auto& f : facturi) {
            if (f.getId() == idFactura) {
                f.adaugaServiciu(denumire, pret);
                Logger::info("Serviciu adaugat la factura #" + std::to_string(idFactura));
                return;
            }
        }
        throw FacturaInvalidaException("Factura #" + std::to_string(idFactura) + " negasita");
    }

    void platesteFactura(int idFactura) {
        for (auto& f : facturi) {
            if (f.getId() == idFactura) {
                f.marcheazaPlatita();
                Logger::critic("PLATA: Factura #" + std::to_string(idFactura) + " marcata platita");
                return;
            }
        }
        throw FacturaInvalidaException("Factura #" + std::to_string(idFactura) + " negasita");
    }

    void listeazaFacturi() const {
        if (facturi.empty()) { std::cout << "  Nu exista facturi.\n"; return; }
        for (const auto& f : facturi) { f.afiseaza(); std::cout << "\n"; }
    }

    // ================================================================
    //  CSV  –  Salvare / Incarcare
    // ================================================================
    void salveazaCSV() {
        CSVManager::salveazaPacienti(pacienti);
        CSVManager::salveazaAngajati(angajati);
        CSVManager::salveazaProgramari(programari);
        CSVManager::salveazaFacturi(facturi);
        Logger::info("Date salvate in fisiere CSV (director: data/)");
    }

    void incarcaCSV() {
        pacienti.clear();
        angajati.clear();
        programari.clear();
        facturi.clear();
        nextIdPacient = nextIdAngajat = nextIdProgramare = nextIdFactura = 1;

        CSVManager::incarcaPacienti(pacienti,    nextIdPacient);
        CSVManager::incarcaAngajati(angajati,    nextIdAngajat);
        CSVManager::incarcaProgramari(programari, nextIdProgramare);
        CSVManager::incarcaFacturi(facturi,       nextIdFactura);
        Logger::info("Date incarcate din fisiere CSV (director: data/)");
    }

    // ================================================================
    //  DATE DE TEST
    // ================================================================
    void incarcaDateDemo() {
        adaugaMedic("Ionescu", "Alexandru", 8500.0, "Cardiologie", 12);
        adaugaMedic("Popescu", "Maria",     9200.0, "Chirurgie",   18);
        adaugaMedic("Dumitrescu","Radu",    7800.0, "Neurologie",   8);
        adaugaAsistent("Manea", "Elena",    4200.0, "ATI");
        adaugaAsistent("Stoica","Bogdan",   3900.0, "Urgente");

        adaugaPacient("Popa",    "Ion",    "1850312345678", 39);
        adaugaPacient("Vasilescu","Ioana", "2900615234567", 34);
        adaugaPacient("Dinu",   "Mihai",  "1751220456789", 50);

        adaugaProgramare(1, 1, "2025-03-15", "09:00", "Control cardiac");
        adaugaProgramare(2, 2, "2025-03-16", "10:30", "Consultatie pre-operatorie");
        adaugaProgramare(3, 3, "2025-03-17", "11:00", "EEG si evaluare neurologica");

        Logger::info("Date demo incarcate cu succes");
    }
};

#include <iomanip>
