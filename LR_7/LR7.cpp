#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// =========================================================================
// LABORATORNAYa RABOTA 7
// Nasledovanie, virtual'nye funkcii, polimorfizm
// Konsol'naya versiya (bez grafiki)
// =========================================================================

// -------------------------------------------------------------------------
// BAZOVYY KLASS Point (Tochka)
// -------------------------------------------------------------------------
class Point {
protected:
    int X, Y;           // koordinaty
    int Cvet;           // cvet

public:
    // Konstruktor
    Point() {
        X = 0;
        Y = 0;
        Cvet = 1;
    }

    // Inicializaciya tochki
    void Init(int XN, int YN, int Color) {
        X = XN;
        Y = YN;
        Cvet = Color;
    }

    // Virtual'nyy metod otobrazheniya (budet pereopredelen)
    virtual void Show() {
        cout << "Tochka (" << X << "," << Y << "), cvet " << Cvet << endl;
    }

    // Virtual'nyy metod skrytiya (budet pereopredelen)
    virtual void Hide() {
        cout << "Skryt' tochku (" << X << "," << Y << ")" << endl;
    }

    // Poluchit' koordinaty
    void Locat(int& XL, int& YL) {
        XL = X;
        YL = Y;
    }

    // Metod dvizheniya
    virtual void Fly(int Cost) {
        Show();
        
        int XX, YY;
        for (int i = 0; i < 5; i++) {
            Locat(XX, YY);
            
            // Sluchaynoe peremeshchenie
            XX = XX + (rand() % (2 * Cost + 1) - Cost);
            YY = YY + (rand() % (2 * Cost + 1) - Cost);
            
            Hide();
            X = XX;
            Y = YY;
            Show();
        }
    }
};

// -------------------------------------------------------------------------
// KLASS Krug (Krug) - NASLEDNIK Point
// -------------------------------------------------------------------------
class Krug : public Point {
protected:
    int Radius;         // radius

public:
    // Konstruktor
    Krug() : Point() {
        Radius = 0;
    }

    // Inicializaciya kruga
    void Init(int XN, int YN, int R, int Color) {
        Point::Init(XN, YN, Color);
        Radius = R;
        Show();
    }

    // Otobrazhenie kruga
    virtual void Show() {
        cout << "Krug s centrom (" << X << "," << Y << "), radius " << Radius;
        cout << ", cvet " << Cvet << endl;
    }

    // Skrytie kruga
    virtual void Hide() {
        cout << "Skryt' krug s centrom (" << X << "," << Y << ")" << endl;
    }

    // Izmenenie radiusa (suzhenie-rasshirenie)
    void ChangeRadius(int delta) {
        Hide();
        Radius = Radius + delta;
        Show();
    }
};

// -------------------------------------------------------------------------
// KLASS Ring (Kol'co) - NASLEDNIK Krug
// -------------------------------------------------------------------------
class Ring : public Krug {
protected:
    int Width;          // tolshchina kol'ca

public:
    // Konstruktor
    Ring() : Krug() {
        Width = 0;
    }

    // Inicializaciya kol'ca
    void Init(int XN, int YN, int R, int Color, int Wid) {
        Krug::Init(XN, YN, R, Color);
        Width = Wid;
        Show();
    }

    // Otobrazhenie kol'ca
    virtual void Show() {
        cout << "Kol'co s centrom (" << X << "," << Y << "), radius " << Radius;
        cout << ", shirina " << Width << ", cvet " << Cvet << endl;
    }
};

// -------------------------------------------------------------------------
// GLAVNAYa FUNKCIYa
// -------------------------------------------------------------------------
int main() {
    // Inicializaciya generatora sluchaynyh chisel
    srand(time(NULL));
    
    cout << "=== LABORATORNAYa RABOTA 7 ===\n\n";
    
    // 1. Sozdanie kruga
    cout << "1. Sozdanie kruga:\n";
    Krug testKrug;
    testKrug.Init(150, 40, 50, 1);
    cout << endl;
    
    // 2. Sozdanie kol'ca
    cout << "2. Sozdanie kol'ca:\n";
    Ring testRing;
    testRing.Init(450, 80, 90, 2, 10);
    cout << endl;
    
    // 3. Dvizhenie kruga
    cout << "3. Dvizhenie kruga:\n";
    testKrug.Fly(20);
    cout << endl;
    
    // 4. Dvizhenie kol'ca
    cout << "4. Dvizhenie kol'ca:\n";
    testRing.Fly(15);
    cout << endl;
    
    // 5. Suzhenie i rasshirenie kruga
    cout << "5. Suzhenie i rasshirenie kruga:\n";
    testKrug.ChangeRadius(10);
    testKrug.ChangeRadius(-20);
    cout << endl;
    
    // 6. Polimorfizm (ukazatel' na bazovyy klass)
    cout << "6. Polimorfizm (ukazatel' Point na ob'ekt Ring):\n";
    Point* ptr;
    ptr = &testRing;
    ptr->Show();
    cout << endl;
    
    // 7. Dopolnitel'noe dvizhenie
    cout << "7. Dopolnitel'noe dvizhenie kruga:\n";
    testKrug.Fly(10);
    
    cout << "\n=== PROGRAMMA ZAVERShENA ===\n";
    
    return 0;
}