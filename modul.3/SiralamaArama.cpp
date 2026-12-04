#include <iostream>
#include <iomanip>
#include <limits>
#include "SiralamaArama.h"

KitapListe::KitapListe() : bas(nullptr), son(nullptr), adet(0) {}

KitapListe::~KitapListe() {
    while (bas != nullptr) {
        Dugum* gecici = bas;
        bas = bas->sonraki;
        delete gecici;
    }
}

int KitapListe::boyut() const { return adet; }

bool KitapListe::idVar(int id) const {
    for (Dugum* p = bas; p != nullptr; p = p->sonraki)
        if (p->veri.id == id) return true;
    return false;
}

bool KitapListe::ekle(const Kitap& k) {
    if (idVar(k.id)) return false;
    Dugum* yeni = new Dugum{ k, nullptr };
    if (bas == nullptr) {
        bas = son = yeni;
    }
    else {
        son->sonraki = yeni;
        son = yeni;
    }
    adet++;
    return true;
}

Kitap* KitapListe::diziyeAktar() const {
    if (adet == 0) return nullptr;
    Kitap* dizi = new Kitap[adet];
    int i = 0;
    for (Dugum* p = bas; p != nullptr; p = p->sonraki)
        dizi[i++] = p->veri;
    return dizi;
}

void tabloYaz(const Kitap* dizi, int n) {
    cout << left
        << setw(8) << "ID"
        << setw(30) << "Baslik"
        << setw(22) << "Yazar"
        << setw(8) << "Sayfa" << "\n";
    cout << string(68, '-') << "\n";
    for (int i = 0; i < n; i++) {
        cout << left
            << setw(8) << dizi[i].id
            << setw(30) << dizi[i].baslik.substr(0, 28)
            << setw(22) << dizi[i].yazar.substr(0, 20)
            << setw(8) << dizi[i].sayfa << "\n";
    }
    cout << string(68, '-') << "\n";
}

void kabarcikSirala(Kitap* a, int n, Sayac& s) {
    for (int i = 0; i < n - 1; i++) {
        bool degisti = false;
        for (int j = 0; j < n - 1 - i; j++) {
            s.karsilastirma++;
            if (a[j].sayfa > a[j + 1].sayfa) {
                Kitap gecici = a[j];
                a[j] = a[j + 1];
                a[j + 1] = gecici;
                s.takas++;
                degisti = true;
            }
        }
        if (!degisti) break;
    }
}

void eklemeSirala(Kitap* a, int n, Sayac& s) {
    for (int i = 1; i < n; i++) {
        Kitap anahtar = a[i];
        int j = i - 1;
        while (j >= 0) {
            s.karsilastirma++;
            if (a[j].sayfa > anahtar.sayfa) {
                a[j + 1] = a[j];
                s.kaydirma++;
                j--;
            }
            else {
                break;
            }
        }
        a[j + 1] = anahtar;
    }
}

static void degistir(Kitap& x, Kitap& y, Sayac& s) {
    Kitap gecici = x;
    x = y;
    y = gecici;
    s.takas++;
}

static int bol(Kitap* a, int dusuk, int yuksek, Sayac& s) {
    int orta = dusuk + (yuksek - dusuk) / 2;
    if (orta != yuksek) degistir(a[orta], a[yuksek], s);

    int pivot = a[yuksek].id;
    int i = dusuk - 1;
    for (int j = dusuk; j < yuksek; j++) {
        s.karsilastirma++;
        if (a[j].id < pivot) {
            i++;
            if (i != j) degistir(a[i], a[j], s);
        }
    }
    if (i + 1 != yuksek) degistir(a[i + 1], a[yuksek], s);
    return i + 1;
}

void hizliSirala(Kitap* a, int dusuk, int yuksek, Sayac& s) {
    if (dusuk < yuksek) {
        int p = bol(a, dusuk, yuksek, s);
        hizliSirala(a, dusuk, p - 1, s);
        hizliSirala(a, p + 1, yuksek, s);
    }
}

int ikiliArama(const Kitap* a, int n, int aranan, int& adimSayisi) {
    int sol = 0, sag = n - 1;
    adimSayisi = 0;
    while (sol <= sag) {
        adimSayisi++;
        int orta = sol + (sag - sol) / 2;
        if (a[orta].id == aranan) return orta;
        if (a[orta].id < aranan) sol = orta + 1;
        else                     sag = orta - 1;
    }
    return -1;
}

int sayiAl(const string& mesaj) {
    int deger;
    while (true) {
        cout << mesaj;
        if (cin >> deger) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return deger;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Gecersiz giris\n";
    }
}

string metinAl(const string& mesaj) {
    string s;
    cout << mesaj;
    getline(cin, s);
    return s;
}

void islem2(KitapListe& liste) {
    Kitap ornek[] = {
        {105, "Veri Yapilari",        "Ali Yilmaz",     420},
        {101, "Algoritmalar",         "Ayse Demir",     650},
        {110, "C++ Programlama",      "Mehmet Kaya",    380},
        {103, "Yapay Zeka",           "Zeynep Arslan",  720},
        {108, "Isletim Sistemleri",   "Can Ozturk",     540},
        {102, "Veritabani",           "Elif Sahin",     300},
        {107, "Bilgisayar Aglari",    "Burak Celik",    610},
        {104, "Yazilim Muhendisligi", "Selin Aydin",    450}
    };
    int eklenen = 0;
    for (const Kitap& k : ornek)
        if (liste.ekle(k)) eklenen++;
}

void sonucYaz(const string& ad, const Kitap* dizi,
    int n, const Sayac& s, bool kaydirmaMi) {
    cout << "\n" << ad << "\n";
    tabloYaz(dizi, n);
    cout << "Karsilastirma sayisi : " << s.karsilastirma << "\n";
    if (kaydirmaMi) cout << "Kaydirma sayisi      : " << s.kaydirma << "\n";
    else             cout << "Takas sayisi         : " << s.takas << "\n";
}

void islem1(KitapListe& liste) {
    Kitap k;
    k.id = sayiAl("ID            : ");
    if (liste.idVar(k.id)) {
        cout << "Bu ID kayitli\n";
        return;
    }
    k.baslik = metinAl("Baslik        : ");
    k.yazar = metinAl("Yazar         : ");
    k.sayfa = sayiAl("Sayfa sayisi  : ");
    if (k.sayfa <= 0) {
        cout << "Gecersiz sayfa sayisi\n";
        return;
    }
    liste.ekle(k);
}

void islem3(const KitapListe& liste) {
    if (liste.boyut() == 0) { cout << "Liste bos.\n"; return; }
    Kitap* dizi = liste.diziyeAktar();
    tabloYaz(dizi, liste.boyut());
    delete[] dizi;
}

void islem4(const KitapListe& liste) {
    if (liste.boyut() == 0) { cout << "Liste bos.\n"; return; }
    int n = liste.boyut();
    Kitap* dizi = liste.diziyeAktar();
    Sayac s;
    kabarcikSirala(dizi, n, s);
    sonucYaz("Bubble Sort", dizi, n, s, false);
    delete[] dizi;
}

void islem5(const KitapListe& liste) {
    if (liste.boyut() == 0) { cout << "Liste bos.\n"; return; }
    int n = liste.boyut();
    Kitap* dizi = liste.diziyeAktar();
    Sayac s;
    eklemeSirala(dizi, n, s);
    sonucYaz("Insertion Sort", dizi, n, s, true);
    delete[] dizi;
}

void islem6(const KitapListe& liste) {
    if (liste.boyut() == 0) { cout << "Liste bos.\n"; return; }
    int n = liste.boyut();
    Kitap* dizi = liste.diziyeAktar();
    Sayac s;
    hizliSirala(dizi, 0, n - 1, s);
    sonucYaz("Quick Sort", dizi, n, s, false);
    delete[] dizi;
}

void islem7(const KitapListe& liste) {
    if (liste.boyut() == 0) { cout << "Liste bos.\n"; return; }
    int n = liste.boyut();

    Kitap* dizi = liste.diziyeAktar();
    Sayac s;
    hizliSirala(dizi, 0, n - 1, s);

    int aranan = sayiAl("Aranacak kitap ID'si: ");
    int adim = 0;
    int indeks = ikiliArama(dizi, n, aranan, adim);

    if (indeks != -1) {
        cout << "Bulundu\n";
        cout << "Baslik: " << dizi[indeks].baslik
            << " | Yazar: " << dizi[indeks].yazar
            << " | Sayfa: " << dizi[indeks].sayfa << "\n";
    }
    else {
        cout << "Bulunamadi\n";
    }
    cout << "Arama adim sayisi: " << adim << "\n";
    delete[] dizi;
}

int main() {
    KitapListe liste;
    int secim;

    do {
        cout << "\n"
            << "1 - Kitap ekle\n"
            << "2 - Ornek veri yukle\n"
            << "3 - Listeyi goster\n"
            << "4 - Bubble Sort\n"
            << "5 - Insertion Sort\n"
            << "6 - Quick Sort\n"
            << "7 - Binary Search\n"
            << "0 - Cikis\n";
        secim = sayiAl("Seciminiz: ");

        switch (secim) {
        case 1: islem1(liste); break;
        case 2: islem2(liste); break;
        case 3: islem3(liste); break;
        case 4: islem4(liste); break;
        case 5: islem5(liste); break;
        case 6: islem6(liste); break;
        case 7: islem7(liste); break;
        case 0: break;
        default: cout << "Gecersiz secim\n";
        }
    } while (secim != 0);

    return 0;
}
