#include <iostream>
#include <stdexcept>
#include <string>
#include <limits>
#include <utility>
#include <iomanip>
using namespace std;

template <typename T>
class Wskaznik {
private:
    T* ptr;

public:
    explicit Wskaznik(T* p = nullptr) : ptr(p) {}
    ~Wskaznik() {
        delete ptr;
    }
    Wskaznik(const Wskaznik&) = delete;
    Wskaznik& operator=(const Wskaznik&) = delete;
    Wskaznik(Wskaznik&& inny) noexcept {
        ptr = inny.ptr;
        inny.ptr = nullptr;
    }
    Wskaznik& operator=(Wskaznik&& inny) noexcept {
        if (this != &inny) {
            delete ptr;
            ptr = inny.ptr;
            inny.ptr = nullptr;
        }
        return *this;
    }
    T& operator*() {
        if (ptr == nullptr)
            throw runtime_error("Pusty wskaznik!");
        return *ptr;
    }
    T* operator->() {
        if (ptr == nullptr)
            throw runtime_error("Pusty wskaznik!");
        return ptr;
    }

    T* get() const {
        return ptr;
    }
};

template <typename T>
class Stos {
private:
    struct Wezel {
        T dane;
        Wezel* nastepny;

        Wezel(T d, Wezel* n = nullptr)
            : dane(d), nastepny(n) {}
            };
    Wezel* gora;
    int rozmiar;


public:
    Stos() : gora(nullptr), rozmiar(0) {}
    ~Stos() {
        while (gora != nullptr) {
            Wezel* temp = gora;
            gora = gora->nastepny;
            delete temp;
        }
    }
    Stos(const Stos&) = delete;
    Stos& operator=(const Stos&) = delete;

    Stos(Stos&& inny) noexcept
        : gora(inny.gora), rozmiar(inny.rozmiar) {
        inny.gora = nullptr;
        inny.rozmiar = 0;
    }

    Stos& operator=(Stos&& inny) noexcept {
        if (this != &inny) {
            while (gora != nullptr) {
                Wezel* temp = gora;
                gora = gora->nastepny;
                delete temp;
            }
            gora = inny.gora;
            rozmiar = inny.rozmiar;

            inny.gora = nullptr;
            inny.rozmiar = 0;
        }
        return *this;
    }

    void push(T wartosc) {
        gora = new Wezel(wartosc, gora);
        rozmiar++;
    }

    T pop() {
        if (gora == nullptr)
            throw underflow_error("Stos jest pusty!");

        Wezel* temp = gora;
        T wartosc = temp->dane;

        gora = gora->nastepny;
        delete temp;
        rozmiar--;

        return wartosc;
    }

    bool empty() const {
        return gora == nullptr;
    }

    int size() const {
        return rozmiar;
    }
};

template <typename T>
class Lista {
private:
    struct Wezel {
        T dane;
        Wezel* nastepny;

        Wezel(T d) : dane(d), nastepny(nullptr) {}
    };

    Wezel* poczatek;
    Wezel* koniec;
    int rozmiar;

public:
    Lista() : poczatek(nullptr), koniec(nullptr), rozmiar(0) {}

    ~Lista() {
        while (poczatek != nullptr) {
            Wezel* temp = poczatek;
            poczatek = poczatek->nastepny;
            delete temp;
        }
    }

    Lista(const Lista&) = delete;
    Lista& operator=(const Lista&) = delete;

    Lista(Lista&& inny) noexcept
        : poczatek(inny.poczatek),
          koniec(inny.koniec),
          rozmiar(inny.rozmiar) {
        inny.poczatek = nullptr;
        inny.koniec = nullptr;
        inny.rozmiar = 0;
    }

    Lista& operator=(Lista&& inny) noexcept {
        if (this != &inny) {
            while (poczatek != nullptr) {
                Wezel* temp = poczatek;
                poczatek = poczatek->nastepny;
                delete temp;
            }

            poczatek = inny.poczatek;
            koniec = inny.koniec;
            rozmiar = inny.rozmiar;

            inny.poczatek = nullptr;
            inny.koniec = nullptr;
            inny.rozmiar = 0;
        }
        return *this;
    }

    void dodaj(T wartosc) {
        Wezel* nowy = new Wezel(wartosc);

        if (poczatek == nullptr) {
            poczatek = nowy;
            koniec = nowy;
        }
        else {
            koniec->nastepny = nowy;
            koniec = nowy;
        }

        rozmiar++;
    }

    T pobierz() const {
        if (poczatek == nullptr)
            throw underflow_error("Lista jest pusta!");

        return poczatek->dane;
    }

   void wypisz() const {
    Wezel* temp = poczatek;

    while (temp != nullptr) {
        cout << left << setw(12) << temp->dane.first
             << temp->dane.second << endl;

        temp = temp->nastepny;
    }
}
    bool empty() const {
        return poczatek == nullptr;
    }

    int size() const {
        return rozmiar;
    }
};

template <typename T>
class Singleton {
public:
    static T& getInstance() {
        static T instancja;
        return instancja;
    }

    Singleton() = delete;
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
};

string fizzBuzz(int liczba) {
    if (liczba % 15 == 0)
        return "FizzBuzz";

    if (liczba % 3 == 0)
        return "Fizz";

    if (liczba % 5 == 0)
        return "Buzz";

    return to_string(liczba);
}

int main() {
    try {
        int n;

        cout << "Podaj liczbe koncowa: ";
        cin >> n;

        if (cin.fail() || n < 1 || n > 100000)
            throw invalid_argument("Niepoprawna liczba!");

        Stos<pair<int, string>>& stos =
    Singleton<Stos<pair<int, string>>>::getInstance();

Lista<pair<int, string>>& lista =
    Singleton<Lista<pair<int, string>>>::getInstance();
       for (int i = 1; i <= n; i++) {
    string wynik = fizzBuzz(i);

    stos.push({i, wynik});
    lista.dodaj({i, wynik});
}

       cout << "\nWYNIKI Z LISTY:\n";
cout << "------------------------------\n";
cout << left << setw(12) << "Liczba" << "Wynik\n";
cout << "------------------------------\n";

lista.wypisz();

cout << "\nWYNIKI ZE STOSU (OD KONCA):\n";
cout << "------------------------------\n";

while (!stos.empty()) {
    auto wynik = stos.pop();
    cout << left << setw(12) << wynik.first
         << wynik.second << endl;
}
}
    catch (const exception& e) {
        cerr << "Blad: " << e.what() << endl;}

    return 0;
}
