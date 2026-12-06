#pragma once
#include <string>

using namespace std;

struct Kitap {
    int    id;
    string baslik;
    string yazar;
    int    sayfa;
};

struct Dugum {
    Kitap  veri;
    Dugum* sonraki;
};

struct Sayac {
    long long karsilastirma = 0;
    long long takas = 0;
    long long kaydirma = 0;
};

class KitapListe {
private:
    Dugum* bas;
    Dugum* son;
    int    adet;

public:
    KitapListe();
    ~KitapListe();
    KitapListe(const KitapListe&) = delete;
    KitapListe& operator=(const KitapListe&) = delete;

    int boyut() const;
    bool idVar(int id) const;
    bool ekle(const Kitap& k);
    Kitap* diziyeAktar() const;
};

void tabloYaz(const Kitap* dizi, int n);
void kabarcikSirala(Kitap* a, int n, Sayac& s);
void eklemeSirala(Kitap* a, int n, Sayac& s);
void hizliSirala(Kitap* a, int dusuk, int yuksek, Sayac& s);
int ikiliArama(const Kitap* a, int n, int aranan, int& adimSayisi);
