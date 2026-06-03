#include <iostream>
#include <cassert>
#include <stdexcept>
#include "../include/Programare.h"
#include "../include/Factura.h"
#include "../include/Angajat.h"
#include "../include/Exceptii.h"

// ---- mini test runner ----
int passed = 0, failed = 0;

#define TEST(name, expr) \
    do { \
        try { \
            bool _ok = (expr); \
            if (_ok) { std::cout << "  [PASS] " name "\n"; ++passed; } \
            else     { std::cout << "  [FAIL] " name "\n"; ++failed; } \
        } catch (const std::exception& e) { \
            std::cout << "  [FAIL] " name " (exceptie: " << e.what() << ")\n"; ++failed; \
        } \
    } while(0)

#define TEST_THROW(name, expr, ExType) \
    do { \
        try { expr; std::cout << "  [FAIL] " name " (nu s-a aruncat exceptia)\n"; ++failed; } \
        catch (const ExType&) { std::cout << "  [PASS] " name "\n"; ++passed; } \
        catch (...) { std::cout << "  [FAIL] " name " (exceptie gresita)\n"; ++failed; } \
    } while(0)

// ================================================================
void testeazaProgramare() {
    std::cout << "\n  --- Teste Programare ---\n";

    // Programare valida
    TEST("Programare valida se construieste",
        (Programare(1,1,1,"2025-05-10","09:00","Control"), true));

    // Date invalide
    TEST_THROW("Data invalida arunca exceptie",
        Programare(1,1,1,"99-99-99","09:00","x"),
        ProgramareInvalidaException);

    TEST_THROW("Ora invalida arunca exceptie",
        Programare(1,1,1,"2025-05-10","25:70","x"),
        ProgramareInvalidaException);

    TEST_THROW("ID pacient 0 arunca exceptie",
        Programare(1,0,1,"2025-05-10","09:00","x"),
        ProgramareInvalidaException);

    // Status
    {
        Programare p(1,1,1,"2025-05-10","09:00","test");
        p.confirm();
        TEST("Status dupa confirmare = CONFIRMATA",
            p.getStatus() == Programare::Status::CONFIRMATA);
        p.anuleaza();
        TEST("Status dupa anulare = ANULATA",
            p.getStatus() == Programare::Status::ANULATA);
    }
}

// ================================================================
void testeazaFactura() {
    std::cout << "\n  --- Teste Factura ---\n";

    // Factura valida
    TEST("Factura valida se construieste",
        (Factura(1,1,1,"2025-05-10"), true));

    TEST_THROW("Factura cu ID pacient invalid arunca exceptie",
        Factura(1,0,1,"2025-05-10"),
        FacturaInvalidaException);

    {
        Factura f(1,1,1,"2025-05-10");
        f.adaugaServiciu("Consultatie", 300.0);
        f.adaugaServiciu("Analize", 150.0);
        TEST("Total factura 2 servicii = 450",
            f.calculeazaTotal() == 450.0);
    }

    {
        Factura f(1,1,1,"2025-05-10");
        TEST_THROW("Factura fara servicii nu poate fi platita",
            f.marcheazaPlatita(),
            FacturaInvalidaException);
    }

    {
        Factura f(1,1,1,"2025-05-10");
        TEST_THROW("Pret negativ arunca exceptie",
            f.adaugaServiciu("test", -10.0),
            FacturaInvalidaException);
    }

    {
        Factura f(1,1,1,"2025-05-10");
        f.adaugaServiciu("Consultatie", 200.0);
        f.marcheazaPlatita();
        TEST("Factura platita = true", f.estePlatita());
    }
}

// ================================================================
void testeazaPolimorfism() {
    std::cout << "\n  --- Teste Polimorfism calcul cost ---\n";

    Medic    m(1,"Ion","Pop",8000,"Chirurgie",10);
    Asistent a(2,"Ana","Miu",4000,"ATI");

    // Chirurgie: 200 + 10*50 + 500 = 1200
    TEST("Medic Chirurgie cost = 1200",
        m.calculeazaCostServicii() == 1200.0);

    // ATI: 150
    TEST("Asistent ATI cost = 150",
        a.calculeazaCostServicii() == 150.0);

    // Polimorfism prin pointer de baza
    Angajat* pa = &m;
    TEST("Polimorfism ptr baza -> Medic calcul corect",
        pa->calculeazaCostServicii() == 1200.0);
}

// ================================================================
int main() {
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════╗\n";
    std::cout << "  ║  TESTE UNITARE - SISTEM SPITAL   ║\n";
    std::cout << "  ╚══════════════════════════════════╝\n";

    testeazaProgramare();
    testeazaFactura();
    testeazaPolimorfism();

    std::cout << "\n  ══════════════════════════════════\n";
    std::cout << "  Rezultate: " << passed << " PASS, " << failed << " FAIL\n";
    std::cout << "  ══════════════════════════════════\n\n";

    return failed == 0 ? 0 : 1;
}
