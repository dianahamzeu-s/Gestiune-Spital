#include <iostream>
#include <string>
#include <limits>
#include "SpitalManager.h"

// ============================================================
//  Utilitare UI
// ============================================================
static void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void pauza() {
    std::cout << "\n  Apasa ENTER pentru a continua...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

static int citesteOptiune(int min, int max) {
    int opt;
    while (true) {
        std::cout << "\n  Optiune [" << min << "-" << max << "]: ";
        if (std::cin >> opt && opt >= min && opt <= max) {
            std::cin.ignore();
            return opt;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  !! Optiune invalida. Incearca din nou.\n";
    }
}

static std::string citesteString(const std::string& prompt) {
    std::cout << "  " << prompt;
    std::string val;
    std::getline(std::cin, val);
    return val;
}

static int citesteInt(const std::string& prompt) {
    std::cout << "  " << prompt;
    int val;
    std::cin >> val;
    std::cin.ignore();
    return val;
}

static double citesteDouble(const std::string& prompt) {
    std::cout << "  " << prompt;
    double val;
    std::cin >> val;
    std::cin.ignore();
    return val;
}

static void antet(const std::string& titlu) {
    clearScreen();
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════╗\n";
    std::cout << "  ║  SISTEM GESTIUNE SPITAL                  ║\n";
    std::cout << "  ╠══════════════════════════════════════════╣\n";
    std::cout << "  ║  " << std::left << std::setw(41) << titlu << "║\n";
    std::cout << "  ╚══════════════════════════════════════════╝\n\n";
}

// ============================================================
//  Sub-meniuri
// ============================================================
void meniuPacienti(SpitalManager& sm) {
    while (true) {
        antet("GESTIUNE PACIENTI");
        std::cout << "  1. Adauga pacient\n"
                  << "  2. Listeaza pacienti\n"
                  << "  3. Interneaza pacient\n"
                  << "  4. Externeaza pacient\n"
                  << "  0. Inapoi\n";
        int opt = citesteOptiune(0, 4);
        try {
            if (opt == 0) break;
            else if (opt == 1) {
                antet("ADAUGA PACIENT");
                auto n  = citesteString("Nume: ");
                auto p  = citesteString("Prenume: ");
                auto c  = citesteString("CNP: ");
                int  v  = citesteInt("Varsta: ");
                sm.adaugaPacient(n, p, c, v);
                std::cout << "\n  [OK] Pacient adaugat.\n";
            }
            else if (opt == 2) {
                antet("LISTA PACIENTI");
                sm.listeazaPacienti();
            }
            else if (opt == 3) {
                antet("INTERNEAZA PACIENT");
                int id = citesteInt("ID pacient: ");
                sm.interneazaPacient(id);
                std::cout << "\n  [OK] Pacient internat.\n";
            }
            else if (opt == 4) {
                antet("EXTERNEAZA PACIENT");
                int id = citesteInt("ID pacient: ");
                sm.externeazaPacient(id);
                std::cout << "\n  [OK] Pacient externat.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "\n  [!!] " << e.what() << "\n";
        }
        pauza();
    }
}

void meniuAngajati(SpitalManager& sm) {
    while (true) {
        antet("GESTIUNE ANGAJATI");
        std::cout << "  1. Adauga medic\n"
                  << "  2. Adauga asistent\n"
                  << "  3. Listeaza angajati\n"
                  << "  4. Costuri servicii (polimorfism)\n"
                  << "  0. Inapoi\n";
        int opt = citesteOptiune(0, 4);
        try {
            if (opt == 0) break;
            else if (opt == 1) {
                antet("ADAUGA MEDIC");
                auto n    = citesteString("Nume: ");
                auto p    = citesteString("Prenume: ");
                double s  = citesteDouble("Salariu (RON): ");
                auto spec = citesteString("Specialitate (ex: Cardiologie): ");
                int ani   = citesteInt("Ani experienta: ");
                sm.adaugaMedic(n, p, s, spec, ani);
                std::cout << "\n  [OK] Medic adaugat.\n";
            }
            else if (opt == 2) {
                antet("ADAUGA ASISTENT");
                auto n   = citesteString("Nume: ");
                auto p   = citesteString("Prenume: ");
                double s = citesteDouble("Salariu (RON): ");
                auto sec = citesteString("Sectie (ex: ATI, Urgente): ");
                sm.adaugaAsistent(n, p, s, sec);
                std::cout << "\n  [OK] Asistent adaugat.\n";
            }
            else if (opt == 3) {
                antet("LISTA ANGAJATI");
                sm.listeazaAngajati();
            }
            else if (opt == 4) {
                antet("COSTURI SERVICII");
                sm.afiseazaCosturiServicii();
            }
        } catch (const std::exception& e) {
            std::cout << "\n  [!!] " << e.what() << "\n";
        }
        pauza();
    }
}

void meniuProgramari(SpitalManager& sm) {
    while (true) {
        antet("GESTIUNE PROGRAMARI");
        std::cout << "  1. Adauga programare\n"
                  << "  2. Listeaza programari\n"
                  << "  3. Schimba status programare\n"
                  << "  0. Inapoi\n";
        int opt = citesteOptiune(0, 3);
        try {
            if (opt == 0) break;
            else if (opt == 1) {
                antet("ADAUGA PROGRAMARE");
                int  idPac   = citesteInt("ID pacient: ");
                int  idMed   = citesteInt("ID medic: ");
                auto data    = citesteString("Data (YYYY-MM-DD): ");
                auto ora     = citesteString("Ora (HH:MM): ");
                auto motiv   = citesteString("Motiv: ");
                sm.adaugaProgramare(idPac, idMed, data, ora, motiv);
                std::cout << "\n  [OK] Programare adaugata.\n";
            }
            else if (opt == 2) {
                antet("LISTA PROGRAMARI");
                sm.listeazaProgramari();
            }
            else if (opt == 3) {
                antet("SCHIMBA STATUS PROGRAMARE");
                int id = citesteInt("ID programare: ");
                std::cout << "  1. Confirma\n  2. Anuleaza\n  3. Finalizeaza\n";
                int s = citesteOptiune(1, 3);
                sm.schimbaStatusProgramare(id, s);
                std::cout << "\n  [OK] Status actualizat.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "\n  [!!] " << e.what() << "\n";
        }
        pauza();
    }
}

void meniuFacturi(SpitalManager& sm) {
    while (true) {
        antet("GESTIUNE FACTURI");
        std::cout << "  1. Emite factura\n"
                  << "  2. Adauga serviciu la factura\n"
                  << "  3. Marcheaza factura platita\n"
                  << "  4. Listeaza facturi\n"
                  << "  0. Inapoi\n";
        int opt = citesteOptiune(0, 4);
        try {
            if (opt == 0) break;
            else if (opt == 1) {
                antet("EMITE FACTURA");
                int  idPac = citesteInt("ID pacient: ");
                int  idPrg = citesteInt("ID programare: ");
                auto data  = citesteString("Data emitere (YYYY-MM-DD): ");
                sm.emiteFactura(idPac, idPrg, data);
                std::cout << "\n  [OK] Factura emisa.\n";
            }
            else if (opt == 2) {
                antet("ADAUGA SERVICIU LA FACTURA");
                int    id  = citesteInt("ID factura: ");
                auto   den = citesteString("Denumire serviciu: ");
                double pr  = citesteDouble("Pret (RON): ");
                sm.adaugaServiciuFactura(id, den, pr);
                std::cout << "\n  [OK] Serviciu adaugat.\n";
            }
            else if (opt == 3) {
                antet("PLATESTE FACTURA");
                int id = citesteInt("ID factura: ");
                sm.platesteFactura(id);
                std::cout << "\n  [OK] Factura marcata platita.\n";
            }
            else if (opt == 4) {
                antet("LISTA FACTURI");
                sm.listeazaFacturi();
            }
        } catch (const std::exception& e) {
            std::cout << "\n  [!!] " << e.what() << "\n";
        }
        pauza();
    }
}

// ============================================================
//  Meniu principal
// ============================================================
void meniuPrincipal(SpitalManager& sm) {
    while (true) {
        antet("MENIU PRINCIPAL");
        std::cout << "  1. Pacienti\n"
                  << "  2. Angajati (Medici & Asistenti)\n"
                  << "  3. Programari\n"
                  << "  4. Facturi\n"
                  << "  ─────────────────────────────────\n"
                  << "  5. Incarcare date demo\n"
                  << "  6. Salveaza date in CSV\n"
                  << "  7. Incarca date din CSV\n"
                  << "  0. Iesire\n";
        int opt = citesteOptiune(0, 7);
        if      (opt == 0) { std::cout << "\n  La revedere!\n\n"; break; }
        else if (opt == 1) meniuPacienti(sm);
        else if (opt == 2) meniuAngajati(sm);
        else if (opt == 3) meniuProgramari(sm);
        else if (opt == 4) meniuFacturi(sm);
        else if (opt == 5) {
            sm.incarcaDateDemo();
            std::cout << "\n  [OK] Date demo incarcate.\n";
            pauza();
        }
        else if (opt == 6) {
            sm.salveazaCSV();
            std::cout << "\n  [OK] Date salvate in directorul data/.\n";
            pauza();
        }
        else if (opt == 7) {
            sm.incarcaCSV();
            std::cout << "\n  [OK] Date incarcate din directorul data/.\n";
            pauza();
        }
    }
}

// ============================================================
//  MAIN
// ============================================================
int main() {
    system("chcp 65001 > nul");
    Logger::init("logs/spital.log");
    SpitalManager sm;


    // Incarcare automata la pornire (daca exista fisiere CSV)
    sm.incarcaCSV();

    meniuPrincipal(sm);

    // Salvare automata la iesire
    sm.salveazaCSV();
    return 0;
}
