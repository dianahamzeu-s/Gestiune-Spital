#pragma once

#include <sys/types.h>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include <iostream>
#include <sys/stat.h>

#include "Pacient.h"
#include "Angajat.h"
#include "Programare.h"
#include "Factura.h"

// ============================================================
//  Utilitare CSV
// ============================================================
namespace csv {

// Scapa un camp CSV: daca contine virgula, ghilimele sau newline
// il inconjoara cu ghilimele si dubleaza ghilimelele interne.
inline std::string escape(const std::string& s) {
    bool needs = (s.find(',') != std::string::npos ||
                  s.find('"') != std::string::npos ||
                  s.find('\n') != std::string::npos);
    if (!needs) return s;
    std::string out = "\"";
    for (char c : s) {
        if (c == '"') out += "\"\"";
        else out += c;
    }
    out += '"';
    return out;
}

// Parseaza o linie CSV si returneaza campurile
inline std::vector<std::string> parseLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string field;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (inQuotes) {
            if (c == '"') {
                if (i + 1 < line.size() && line[i+1] == '"') {
                    field += '"'; ++i;   // ghilimele duble -> una singura
                } else {
                    inQuotes = false;
                }
            } else {
                field += c;
            }
        } else {
            if (c == '"') {
                inQuotes = true;
            } else if (c == ',') {
                fields.push_back(field);
                field.clear();
            } else {
                field += c;
            }
        }
    }
    fields.push_back(field);
    return fields;
}

inline bool fileExists(const std::string& path) {
    struct stat st;
    return stat(path.c_str(), &st) == 0;
}

// Creeaza directorul daca nu exista (POSIX / Windows)
inline void ensureDir(const std::string& dir) {
    mkdir(dir.c_str());
}

} // namespace csv

// ============================================================
//  CSVManager  –  salveaza si incarca toate entitatile
// ============================================================
class CSVManager {
public:
    // ---- PACIENTI ----------------------------------------
    static void salveazaPacienti(const std::vector<Pacient>& pacienti,
                                 const std::string& fisier = "data/pacienti.csv") {
        csv::ensureDir("data");
        std::ofstream f(fisier);
        if (!f) { std::cerr << "[CSV] Nu pot deschide: " << fisier << "\n"; return; }
        f << "id,nume,prenume,cnp,varsta,internat\n";
        for (const auto& p : pacienti) {
            // Extragem nume si prenume separat via getter-ul compus
            // (Pacient::getNume() returneaza "Nume Prenume")
            // Folosim campurile interne prin CSV helpers
            f << p.getId()      << ","
              << csv::escape(p.getCsvNume())    << ","
              << csv::escape(p.getCsvPrenume()) << ","
              << csv::escape(p.getCNP())        << ","
              << p.getVarsta()  << ","
              << (p.esteInternat() ? "1" : "0") << "\n";
        }
        std::cout << "[CSV] Pacienti salvati in " << fisier << "\n";
    }

    static bool incarcaPacienti(std::vector<Pacient>& pacienti,
                                 int& nextId,
                                 const std::string& fisier = "data/pacienti.csv") {
        if (!csv::fileExists(fisier)) return false;
        std::ifstream f(fisier);
        if (!f) return false;
        std::string linie;
        std::getline(f, linie); // sari header
        while (std::getline(f, linie)) {
            if (linie.empty()) continue;
            auto c = csv::parseLine(linie);
            if (c.size() < 6) continue;
            int id     = std::stoi(c[0]);
            bool int_  = (c[5] == "1");
            Pacient p(id, c[1], c[2], c[3], std::stoi(c[4]));
            p.seteazaInternat(int_);
            pacienti.push_back(p);
            if (id >= nextId) nextId = id + 1;
        }
        std::cout << "[CSV] Pacienti incarcati din " << fisier << "\n";
        return true;
    }

    // ---- ANGAJATI ----------------------------------------
    static void salveazaAngajati(const std::vector<std::shared_ptr<Angajat>>& angajati,
                                  const std::string& fisier = "data/angajati.csv") {
        csv::ensureDir("data");
        std::ofstream f(fisier);
        if (!f) { std::cerr << "[CSV] Nu pot deschide: " << fisier << "\n"; return; }
        // rol,id,nume,prenume,salariu,camp_extra1,camp_extra2
        // Medic:    camp_extra1=specialitate, camp_extra2=ani_experienta
        // Asistent: camp_extra1=sectie,       camp_extra2=""
        f << "rol,id,nume,prenume,salariu,extra1,extra2\n";
        for (const auto& a : angajati) {
            f << csv::escape(a->getRol()) << ","
              << a->getId()               << ","
              << csv::escape(a->getCsvNume())    << ","
              << csv::escape(a->getCsvPrenume()) << ","
              << a->getSalariu()          << ",";
            if (a->getRol() == "Medic") {
                auto* m = dynamic_cast<Medic*>(a.get());
                f << csv::escape(m->getSpecialitate()) << ","
                  << m->getAniExperienta();
            } else {
                auto* as = dynamic_cast<Asistent*>(a.get());
                f << csv::escape(as->getSectie()) << ",";
            }
            f << "\n";
        }
        std::cout << "[CSV] Angajati salvati in " << fisier << "\n";
    }

    static bool incarcaAngajati(std::vector<std::shared_ptr<Angajat>>& angajati,
                                  int& nextId,
                                  const std::string& fisier = "data/angajati.csv") {
        if (!csv::fileExists(fisier)) return false;
        std::ifstream f(fisier);
        if (!f) return false;
        std::string linie;
        std::getline(f, linie);
        while (std::getline(f, linie)) {
            if (linie.empty()) continue;
            auto c = csv::parseLine(linie);
            if (c.size() < 6) continue;
            std::string rol  = c[0];
            int id           = std::stoi(c[1]);
            double salariu   = std::stod(c[4]);
            if (rol == "Medic" && c.size() >= 7) {
                angajati.push_back(std::make_shared<Medic>(
                    id, c[2], c[3], salariu, c[5], std::stoi(c[6])));
            } else if (rol == "Asistent") {
                angajati.push_back(std::make_shared<Asistent>(
                    id, c[2], c[3], salariu, c[5]));
            }
            if (id >= nextId) nextId = id + 1;
        }
        std::cout << "[CSV] Angajati incarcati din " << fisier << "\n";
        return true;
    }

    // ---- PROGRAMARI --------------------------------------
    static void salveazaProgramari(const std::vector<Programare>& programari,
                                    const std::string& fisier = "data/programari.csv") {
        csv::ensureDir("data");
        std::ofstream f(fisier);
        if (!f) { std::cerr << "[CSV] Nu pot deschide: " << fisier << "\n"; return; }
        f << "id,id_pacient,id_medic,data,ora,motiv,status\n";
        for (const auto& p : programari) {
            f << p.getId()               << ","
              << p.getIdPacient()        << ","
              << p.getIdMedic()          << ","
              << csv::escape(p.getData()) << ","
              << csv::escape(p.getOra())  << ","
              << csv::escape(p.getMotiv()) << ","
              << csv::escape(Programare::statusToString(p.getStatus())) << "\n";
        }
        std::cout << "[CSV] Programari salvate in " << fisier << "\n";
    }

    static bool incarcaProgramari(std::vector<Programare>& programari,
                                   int& nextId,
                                   const std::string& fisier = "data/programari.csv") {
        if (!csv::fileExists(fisier)) return false;
        std::ifstream f(fisier);
        if (!f) return false;
        std::string linie;
        std::getline(f, linie);
        while (std::getline(f, linie)) {
            if (linie.empty()) continue;
            auto c = csv::parseLine(linie);
            if (c.size() < 7) continue;
            int id = std::stoi(c[0]);
            Programare p(id, std::stoi(c[1]), std::stoi(c[2]), c[3], c[4], c[5]);
            // Restaureaza statusul
            std::string st = c[6];
            if      (st == "CONFIRMATA")  p.confirm();
            else if (st == "ANULATA")     p.anuleaza();
            else if (st == "FINALIZATA")  p.finalizeaza();
            programari.push_back(p);
            if (id >= nextId) nextId = id + 1;
        }
        std::cout << "[CSV] Programari incarcate din " << fisier << "\n";
        return true;
    }

    // ---- FACTURI -----------------------------------------
    // Format: fiecare factura pe un rand; serviciile sunt serializate inline
    // ca perechi "denumire:pret" separate prin '|'
    static void salveazaFacturi(const std::vector<Factura>& facturi,
                                 const std::string& fisier = "data/facturi.csv") {
        csv::ensureDir("data");
        std::ofstream f(fisier);
        if (!f) { std::cerr << "[CSV] Nu pot deschide: " << fisier << "\n"; return; }
        f << "id,id_pacient,id_programare,data_emitere,platita,servicii\n";
        for (const auto& fc : facturi) {
            // Serializam serviciile ca "den1:pret1|den2:pret2|..."
            std::string svc;
            for (const auto& s : fc.getServicii()) {
                if (!svc.empty()) svc += "|";
                svc += s.denumire + ":" + std::to_string(s.pret);
            }
            f << fc.getId()              << ","
              << fc.getIdPacient()       << ","
              << fc.getIdProgramare()    << ","
              << csv::escape(fc.getDataEmitere()) << ","
              << (fc.estePlatita() ? "1" : "0") << ","
              << csv::escape(svc) << "\n";
        }
        std::cout << "[CSV] Facturi salvate in " << fisier << "\n";
    }

    static bool incarcaFacturi(std::vector<Factura>& facturi,
                                int& nextId,
                                const std::string& fisier = "data/facturi.csv") {
        if (!csv::fileExists(fisier)) return false;
        std::ifstream f(fisier);
        if (!f) return false;
        std::string linie;
        std::getline(f, linie);
        while (std::getline(f, linie)) {
            if (linie.empty()) continue;
            auto c = csv::parseLine(linie);
            if (c.size() < 6) continue;
            int id = std::stoi(c[0]);
            Factura fc(id, std::stoi(c[1]), std::stoi(c[2]), c[3]);
            // Restaureaza serviciile
            std::string svcStr = c[5];
            std::istringstream ss(svcStr);
            std::string token;
            while (std::getline(ss, token, '|')) {
                auto sep = token.rfind(':');
                if (sep != std::string::npos) {
                    std::string den  = token.substr(0, sep);
                    double pret      = std::stod(token.substr(sep + 1));
                    fc.adaugaServiciu(den, pret);
                }
            }
            if (c[4] == "1") fc.marcheazaPlatita();
            facturi.push_back(std::move(fc));
            if (id >= nextId) nextId = id + 1;
        }
        std::cout << "[CSV] Facturi incarcate din " << fisier << "\n";
        return true;
    }
};
