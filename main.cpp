#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>

using namespace std;


class Move {
private:
    string ad;
    int guc;
public:
    Move(string ad = "", int guc = 0) : ad(ad), guc(guc) {}
    string getAd() const { return ad; }
    int getGuc() const { return guc; }
};


class Pokeball {
private:
    string ad;
    int yakalamaOrani;
public:
    Pokeball(string ad = "", int oran = 0) : ad(ad), yakalamaOrani(oran) {}
    string getAd() const { return ad; }
    int getOran() const { return yakalamaOrani; }
};


class Pokemon {
private:
    string ad;
    int hp, maxHP;
    int saldiri, savunma, hiz;
    int seviye, deneyim;
    vector<Move> hareketler;

public:
    Pokemon(string ad = "", int hp = 0, int sal = 0, int sav = 0, int hiz = 0)
        : ad(ad), hp(hp), maxHP(hp), saldiri(sal), savunma(sav), hiz(hiz), seviye(1), deneyim(0) {}

    void addMove(const Move& m) {
        if (hareketler.size() < 4)
            hareketler.push_back(m);
    }

    vector<Move> getHareketler() const { return hareketler; }
    string getAd() const { return ad; }
    int getHP() const { return hp; }
    int getMaxHP() const { return maxHP; }
    int getSaldiri() const { return saldiri; }
    int getSavunma() const { return savunma; }
    int getHiz() const { return hiz; }
    int getSeviye() const { return seviye; }
    int getDeneyim() const { return deneyim; }

    void hasarAl(int miktar) {
        hp -= miktar;
        if (hp < 0) hp = 0;
    }

    void deneyimEkle(int miktar) {
        deneyim += miktar;
        if (deneyim >= 100) {
            seviye++;
            deneyim = 0;
            cout << ad << " seviye atladı! Yeni seviye: " << seviye << endl;
        }
    }
};

class User {
protected:
    string kullaniciAdi;
    string parola;
public:
    User(string ad = "", string sifre = "") : kullaniciAdi(ad), parola(sifre) {}
    virtual void menu() = 0;
    string getAd() const { return kullaniciAdi; }
    string getParola() const { return parola; }
};

// Global veriler
vector<Move> tumHareketler;
vector<Pokemon> tumPokemonlar;

// --- Oyuncu Sýnýfý ---
class Player : public User {
private:
    vector<Pokemon> pokemonlar;
    vector<Pokeball> toplar;
public:
    Player(string ad, string sifre) : User(ad, sifre) {
        pokemonlar.push_back(Pokemon("Pikachu", 35, 55, 40, 90));
        pokemonlar.push_back(Pokemon("Charmander", 39, 52, 43, 65));
        pokemonlar.push_back(Pokemon("Squirtle", 44, 48, 65, 43));
        toplar.push_back(Pokeball("Pokeball", 25));
        toplar.push_back(Pokeball("Greatball", 40));
        toplar.push_back(Pokeball("Ultraball", 75));
    }

    void menu() override {
        int secim;
        do {
            cout << "\n";
            cout << "***************************************\n";
            cout << "************** OYUNCU MENU ************\n";
            cout << "***************************************\n";
            cout << "1. Pokemonlarimi Listele\n";
            cout << "2. Pokemon Sil\n";
            cout << "3. Hareket Et\n";
            cout << "0. Cikis Yap\n";
            cout << "***************************************\n";
            cout << "Seciminiz: ";

            cin >> secim;
            switch (secim) {
                case 1:
    cout << "Pokemonlarin:\n";
    for (int i = 0; i < pokemonlar.size(); i++) {
        const Pokemon& p = pokemonlar[i];
        cout << i + 1 << ". " << endl;
        cout << "Adi: " << p.getAd() << endl;
        cout << "HP: " << p.getHP() << "/" << p.getHP() << endl; // Maks HP bilgisi varsa ayrı değişken kullanılmalı
        cout << "Saldiri: " << p.getSaldiri() << endl;
        cout << "Savunma: " << p.getSavunma() << endl;
        cout << "Hiz: " << p.getHiz() << endl;
        cout << "Seviye: " << p.getSeviye() << endl;
        cout << "Deneyim: " << p.getDeneyim() << " / 100" << endl;
        cout << "Hareketler:\n";
        vector<Move> moves = p.getHareketler();
        for (int j = 0; j < moves.size(); j++) {
            cout << j + 1 << ". " << moves[j].getAd() << " (Guc: " << moves[j].getGuc() << ")\n";
        }
        cout << endl;
    }
    break;

                case 2:
                    if (pokemonlar.size() <= 1) {
                        cout << "Sadece 1 Pokemon kaldigi icin silemezsiniz.\n";
                        break;
                    }
                    for (int i = 0; i < pokemonlar.size(); i++)
                        cout << i + 1 << ". " << pokemonlar[i].getAd() << endl;
                    cout << "Silmek istediginiz Pokemon numarasini girin: ";
                    int silIndex; cin >> silIndex;
                    if (silIndex >= 1 && silIndex <= pokemonlar.size()) {
                        pokemonlar.erase(pokemonlar.begin() + silIndex - 1);
                        cout << "Silindi.\n";
                    } else {
                        cout << "Gecersiz secim.\n";
                    }
                    break;
                case 3:
                    if ((rand() % 100) < 40) {
                        Pokemon rastgele("WildPokemon", 30, 40, 30, 50);
                        cout << "Bir vahsi Pokemon karsina cikti: " << rastgele.getAd() << endl;
                        int altMenu;
                        do {
                            cout << "\n1. Saldir\n2. Pokemon Topu At\n3. Kac\nSecim: ";
                            cin >> altMenu;
                                    if (altMenu == 1) {
    // Oyuncunun sahip olduğu Pokemonları listele
                                cout << "\nPokemon secin:\n";
                                for (int i = 0; i < pokemonlar.size(); i++)
                                    cout << i + 1 << ". " << pokemonlar[i].getAd() << endl;

                                int pSec;
                                cout << "Seciminiz: ";
                                cin >> pSec;

                                if (pSec >= 1 && pSec <= pokemonlar.size()) {
                                    Pokemon& benim = pokemonlar[pSec - 1];
                                    vector<Move> hList = benim.getHareketler();

                                    // HAREKET LİSTESİ BOŞSA UYAR VE ÇIKIŞ
                                    if (hList.empty()) {
                                        cout << "\n" << benim.getAd() << " Pokemonunun hicbir saldirisi yok!\n";
                                        break;
                                    }

                                    // Pokemonun saldırılarını detaylı yazdır
                                    cout << "\n" << benim.getAd() << " Pokemonunun saldirilari:\n";
                                    for (int i = 0; i < hList.size(); i++)
                                        cout << i + 1 << ". " << hList[i].getAd() << " (Guc: " << hList[i].getGuc() << ")\n";

                                    int hSec;
                                    cout << "Bir saldiri secin (1-" << hList.size() << "): ";
                                    cin >> hSec;

                                    if (hSec >= 1 && hSec <= hList.size()) {
                                        string secilenAd = hList[hSec - 1].getAd();
                                        int guc = hList[hSec - 1].getGuc();

                                        // Hasarı uygula ve bilgilendir
                                        rastgele.hasarAl(guc);
                                        cout << "\n" << benim.getAd() << " " << secilenAd << " saldirisini kullandi ve " << guc << " hasar verdi!\n";

                                        // Eğer vahşi Pokemon'un HP'si sıfıra ulaştıysa
                                        if (rastgele.getHP() <= 0) {
                                            cout << "Vahsi " << rastgele.getAd() << " yenildi!\n";
                                            benim.deneyimEkle(50);
                                            break;
                                        }
                                    } else {
                                        cout << "Gecersiz saldiri secimi!\n";
                                    }
                                } else {
                                    cout << "Gecersiz Pokemon secimi!\n";
                                }
                                        }


                                    else if (altMenu == 2) {
                                for (int i = 0; i < toplar.size(); i++)
                                    cout << i + 1 << ". " << toplar[i].getAd() << " (%" << toplar[i].getOran() << ")\n";
                                int tSec; cin >> tSec;
                                if (tSec >= 1 && tSec <= toplar.size()) {
                                    int oran = toplar[tSec - 1].getOran();
                                    if ((rand() % 100) < oran) {
                                        cout << "Pokemon yakalandi!\n";
                                        if (pokemonlar.size() >= 6) {
                                            cout << "6 Pokemonunuz var. Birini silin:\n";
                                            for (int i = 0; i < pokemonlar.size(); i++)
                                                cout << i + 1 << ". " << pokemonlar[i].getAd() << endl;
                                            int sil; cin >> sil;
                                            if (sil >= 1 && sil <= pokemonlar.size())
                                                pokemonlar[sil - 1] = rastgele;
                                        } else {
                                            pokemonlar.push_back(rastgele);
                                        }
                                        break;
                                    } else {
                                        cout << "Pokemon kacmayi basardi.\n";
                                    }
                                }
                            } else if (altMenu == 3) {
                                cout << "Kactiniz.\n";
                            } else {
                                cout << "Gecersiz secim.\n";
                            }
                        } while (altMenu != 3);
                    } else {
                        cout << "Yolda hicbir Pokemon ile karsilasmadiniz.\n";
                    }
                    break;
                case 4:
                    cout << "Cikis yapiliyor...\n";
                    break;
                default:
                    cout << "Gecersiz secim!\n";
            }
        } while (secim != 4);
    }
};

// --- Admin Sýnýfý ---
class Admin : public User {
public:
    Admin(string ad, string sifre) : User(ad, sifre) {}

    void menu() override {
    int secim;
    do {
        cout << "\n";
        cout << "***************************************\n";
        cout << "************* YONETICI MENU ***********\n";
        cout << "***************************************\n";
        cout << "1.  Pokemonlari Listele\n";
        cout << "2.  Pokemon Ekle\n";
        cout << "3.  Pokemon Sil\n";
        cout << "4.  Hareketleri Listele\n";
        cout << "5.  Hareket Ekle\n";
        cout << "6.  Hareket Sil\n";
        cout << "7.  Pokemon Toplarini Listele\n";
        cout << "8.  Pokemon Topu Ekle\n";
        cout << "9.  Pokemon Topu Sil\n";
        cout << "10. Kullanicilari Listele\n";
        cout << "11. Yeni Kullanici Ekle\n";
        cout << "12. Kullanici Sil\n";
        cout << "0.  Cikis Yap\n";
        cout << "***************************************\n";
        cout << "Seciminiz: ";
        cin >> secim;

        switch (secim) {
            case 1: { // Pokemonlari Listele - SADECE İSİM ve NUMARA
    ifstream file("pokemons.txt");
    string line;
    getline(file, line); // başlığı atla

    vector<string> adlar;
    while (getline(file, line)) {
        stringstream ss(line);
        string ad;
        ss >> ad; // sadece adı al
        adlar.push_back(ad);
    }

    cout << "Pokemonlar:\n";
    for (int i = 0; i < adlar.size(); i++)
        cout << i + 1 << ". " << adlar[i] << endl;

    break;
}

            case 2: { // Pokemon Ekle
                ofstream file("pokemons.txt", ios::app);
                string ad; int hp, sal, sav, hiz;
                cout << "Ad: "; cin >> ad;
                cout << "HP: "; cin >> hp;
                cout << "Saldiri: "; cin >> sal;
                cout << "Savunma: "; cin >> sav;
                cout << "Hiz: "; cin >> hiz;
                file << ad << " " << hp << " " << sal << " " << sav << " " << hiz << endl;
                cout << "Pokemon eklendi.\n";
                break;
            }
            case 3: { // Pokemon Sil
                vector<string> satirlar;
                ifstream file("pokemons.txt");
                string line;
                getline(file, line); // başlık
                string header = line;
                while (getline(file, line)) satirlar.push_back(line);
                file.close();

                for (int i = 0; i < satirlar.size(); i++)
                    cout << i + 1 << ". " << satirlar[i] << endl;

                cout << "Silmek istediginiz Pokemon numarasini girin: ";
                int sil; cin >> sil;

                if (sil >= 1 && sil <= satirlar.size()) {
                    satirlar.erase(satirlar.begin() + sil - 1);
                    ofstream out("pokemons.txt");
                    out << header << endl;
                    for (auto& s : satirlar) out << s << endl;
                    cout << "Silme islemi tamamlandi.\n";
                } else {
                    cout << "Gecersiz secim.\n";
                }
                break;
            }
            case 4: { // Hareket Listele
                ifstream file("moves.txt");
                string line;
                getline(file, line);
                while (getline(file, line)) cout << line << endl;
                break;
            }
            case 5: { // Hareket Ekle
                ofstream file("moves.txt", ios::app);
                string ad; int guc;
                cout << "Hareket Adi: "; cin >> ad;
                cout << "Gucu: "; cin >> guc;
                file << ad << " " << guc << endl;
                cout << "Hareket eklendi.\n";
                break;
            }
            case 6: { // Hareket Sil
                vector<string> satirlar;
                ifstream file("moves.txt");
                string line;
                getline(file, line); // başlık
                string header = line;
                while (getline(file, line)) satirlar.push_back(line);
                file.close();

                for (int i = 0; i < satirlar.size(); i++)
                    cout << i + 1 << ". " << satirlar[i] << endl;

                cout << "Silmek istediginiz hareket numarasini girin: ";
                int sil; cin >> sil;

                if (sil >= 1 && sil <= satirlar.size()) {
                    satirlar.erase(satirlar.begin() + sil - 1);
                    ofstream out("moves.txt");
                    out << header << endl;
                    for (auto& s : satirlar) out << s << endl;
                    cout << "Silme islemi tamamlandi.\n";
                } else {
                    cout << "Gecersiz secim.\n";
                }
                break;
            }
            case 7: { // Toplari Listele
                ifstream file("pokeballs.txt");
                string line;
                getline(file, line);
                while (getline(file, line)) cout << line << endl;
                break;
            }
            case 8: { // Top Ekle
                ofstream file("pokeballs.txt", ios::app);
                string ad; int oran;
                cout << "Top Adi: "; cin >> ad;
                cout << "Yakalama Orani: "; cin >> oran;
                file << ad << " " << oran << endl;
                cout << "Top eklendi.\n";
                break;
            }
            case 9: { // Top Sil
                vector<string> satirlar;
                ifstream file("pokeballs.txt");
                string line;
                getline(file, line); // başlık
                string header = line;
                while (getline(file, line)) satirlar.push_back(line);
                file.close();

                for (int i = 0; i < satirlar.size(); i++)
                    cout << i + 1 << ". " << satirlar[i] << endl;

                cout << "Silmek istediginiz top numarasini girin: ";
                int sil; cin >> sil;

                if (sil >= 1 && sil <= satirlar.size()) {
                    satirlar.erase(satirlar.begin() + sil - 1);
                    ofstream out("pokeballs.txt");
                    out << header << endl;
                    for (auto& s : satirlar) out << s << endl;
                    cout << "Silme islemi tamamlandi.\n";
                } else {
                    cout << "Gecersiz secim.\n";
                }
                break;
            }
            case 10: { // Kullanici Listele
                ifstream file("users.txt");
                string line;
                getline(file, line);
                while (getline(file, line)) cout << line << endl;
                break;
            }
            case 11: { // Kullanici Ekle
                ofstream file("users.txt", ios::app);
                string yeniAd, yeniSifre, tipi;
                cout << "Kullanici Adi: "; cin >> yeniAd;
                cout << "Parola: "; cin >> yeniSifre;
                cout << "Tip (admin/player): "; cin >> tipi;
                file << yeniAd << " " << yeniSifre << " " << tipi << endl;
                cout << "Ekleme basarili.\n";
                break;
            }
            case 12: { // Kullanici Sil
                vector<string> satirlar;
                ifstream file("users.txt");
                string line;
                getline(file, line); // başlık
                string header = line;
                while (getline(file, line)) satirlar.push_back(line);
                file.close();

                for (int i = 0; i < satirlar.size(); i++)
                    cout << i + 1 << ". " << satirlar[i] << endl;

                cout << "Silmek istediginiz kullanici numarasini girin: ";
                int sil; cin >> sil;

                if (sil >= 1 && sil <= satirlar.size()) {
                    satirlar.erase(satirlar.begin() + sil - 1);
                    ofstream out("users.txt");
                    out << header << endl;
                    for (auto& s : satirlar) out << s << endl;
                    cout << "Silme islemi tamamlandi.\n";
                } else {
                    cout << "Gecersiz secim.\n";
                }
                break;
            }
            case 0:
                cout << "Cikis yapiliyor...\n";
                break;
            default:
                cout << "Gecersiz secim!\n";
        }
    } while (secim != 0);
}

};

// --- Hareket ve Pokemon Verilerini Yükleme ---
void hareketleriYukle() {
    ifstream file("moves.txt");
    string line;
    getline(file, line);
    while (getline(file, line)) {
        stringstream ss(line);
        string ad; int guc; ss >> ad >> guc;
        tumHareketler.push_back(Move(ad, guc));
    }
}

void pokemonlariYukle() {
    ifstream file("pokemons.txt");
    string line; getline(file, line);
    while (getline(file, line)) {
        stringstream ss(line);
        string ad; int hp, sal, sav, hiz;
        ss >> ad >> hp >> sal >> sav >> hiz;
        Pokemon p(ad, hp, sal, sav, hiz);
        for (int i = 0; i < 4; i++) {
            int idx = rand() % tumHareketler.size();
            p.addMove(tumHareketler[idx]);
        }
        tumPokemonlar.push_back(p);
    }
}

// --- Giriþ Ekraný ---
void girisYap() {
    bool devam = true;
    while (devam) {
        ifstream file("users.txt");
        string line; getline(file, line); // başlık satırı
        string kullanici, parola;
        cout << "Kullanici Adi: "; cin >> kullanici;
        cout << "Parola: "; cin >> parola;
        bool bulundu = false;

        while (getline(file, line)) {
            stringstream ss(line);
            string ad, sifre, rol;
            ss >> ad >> sifre >> rol;
            if (ad == kullanici && sifre == parola) {
                bulundu = true;
                if (rol == "admin") {
                    Admin a(ad, sifre);
                    a.menu();
                } else {
                    Player p(ad, sifre);
                    p.menu();
                }
                break;
            }
        }

        if (!bulundu) {
            char secim;
            cout << "Giris basarisiz!\nTekrar denemek ister misiniz? (E/e = Evet, H/h = Hayir): ";
            cin >> secim;
            if (secim == 'H' || secim == 'h') {
                devam = false;
            }
        } else {
            devam = false;
        }
    }
}

// --- Ana Fonksiyon ---
int main() {
    srand(time(0));
    hareketleriYukle();
    pokemonlariYukle();
    girisYap();
    return 0;
}
