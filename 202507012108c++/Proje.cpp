#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <limits>
#include <algorithm>
#include <iomanip>
#include <sstream>

using namespace std;

// Kampus binalari ve yollarini yoneten sinif.
class Kampus {
private:

    // Kampuste bulunan binalarin isimleri.
    vector<string> binalar = {
        "Rektorluk",
        "Kutuphane",
        "Muhendislik Fakultesi",
        "Yemekhane",
        "Spor Salonu",
        "Egitim Fakultesi"
    };

    // Binalar arasindaki mesafeleri tutan matris.
    vector<vector<int>> matris;

public:

    // Kurucu metot: Kampus haritasini ve mesafeleri olusturur.
    Kampus() {
        int n = static_cast<int>(binalar.size());

        matris.assign(n, vector<int>(n, 0));

        // Binalar arasindaki ornek mesafeler.
        BaglantiEkle(0, 1, 200);
        BaglantiEkle(0, 2, 350);
        BaglantiEkle(1, 2, 150);
        BaglantiEkle(1, 3, 250);
        BaglantiEkle(2, 3, 300);
        BaglantiEkle(2, 5, 400);
        BaglantiEkle(3, 4, 200);
        BaglantiEkle(4, 5, 350);
    }

    // Kampusteki toplam bina sayisini dondurur.
    int BinaSayisi() const {
        return static_cast<int>(binalar.size());
    }

    // Verilen numaraya ait bina ismini dondurur.
    string BinaAdi(int numara) const {
        return binalar[numara];
    }

    // Iki bina arasindaki mesafeyi matrise kaydeder.
    // Kampus cift yonlu oldugu icin iki hucreye de yazilir.
    void BaglantiEkle(int bina1, int bina2, int mesafe) {
        matris[bina1][bina2] = mesafe;
        matris[bina2][bina1] = mesafe;
    }

    // Kampusteki butun binalari numaralariyla listeler.
    void BinalariGoster() const {

        cout << "\n========== KAMPUS BINALARI ==========\n";

        for (int i = 0; i < BinaSayisi(); i++) {
            cout << "[" << i << "] " << binalar[i] << '\n';
        }

        cout << "=====================================\n";
    }

    // Komsuluk matrisini ekrana yazdirir.
    void MatrisiGoster() const {

        cout << "\n========== KOMŞULUK MATRISI ==========\n";

        cout << "       ";

        // Sutun numaralarini yazdirir.
        for (int i = 0; i < BinaSayisi(); i++) {
            cout << setw(5) << i;
        }

        cout << '\n';

        // Matrisin tum elemanlarini ekrana yazdirir.
        for (int i = 0; i < BinaSayisi(); i++) {

            cout << setw(5) << i << "  ";

            for (int j = 0; j < BinaSayisi(); j++) {
                cout << setw(5) << matris[i][j];
            }

            cout << '\n';
        }

        cout << "\n0 = Baglanti yok.\n";
        cout << "Diger sayilar mesafeyi metre olarak gosterir.\n";
    }

    // BFS: Genislik oncelikli arama algoritmasi.
    // Queue (kuyruk) veri yapisini kullanir.
    void BFS(int baslangic) const {

        vector<bool> ziyaretEdildi(BinaSayisi(), false);

        queue<int> kuyruk;

        // Baslangic binasi ziyaret edildi olarak isaretlenir.
        ziyaretEdildi[baslangic] = true;

        // Baslangic binasi kuyruga eklenir.
        kuyruk.push(baslangic);

        int sira = 1;

        cout << "\n========== BFS ALGORITMASI ==========\n";

        // Kuyruk bosalana kadar islem devam eder.
        while (!kuyruk.empty()) {

            // Kuyruktaki ilk eleman alinir.
            int mevcut = kuyruk.front();

            kuyruk.pop();

            cout << sira << ". " << binalar[mevcut] << '\n';

            sira++;

            // Mevcut binanin komsulari kontrol edilir.
            for (int i = 0; i < BinaSayisi(); i++) {

                if (matris[mevcut][i] > 0 &&
                    !ziyaretEdildi[i]) {

                    // Bina ziyaret edildi olarak isaretlenir.
                    ziyaretEdildi[i] = true;

                    // Kuyruga eklenir.
                    kuyruk.push(i);
                }
            }
        }

        cout << "BFS islemi tamamlandi.\n";
    }

    // DFS: Derinlik oncelikli arama algoritmasi.
    void DFS(int baslangic) const {

        vector<bool> ziyaretEdildi(BinaSayisi(), false);

        int sira = 1;

        cout << "\n========== DFS ALGORITMASI ==========\n";

        // DFS islemini baslatir.
        DFSGez(baslangic, ziyaretEdildi, sira);

        cout << "DFS islemi tamamlandi.\n";
    }

private:

    // DFS algoritmasinin ozyinelemeli yardimci metodu.
    void DFSGez(
        int mevcut,
        vector<bool>& ziyaretEdildi,
        int& sira
    ) const {

        // Bulunulan bina ziyaret edildi olarak isaretlenir.
        ziyaretEdildi[mevcut] = true;

        cout << sira << ". " << binalar[mevcut] << '\n';

        sira++;

        // Bulunulan binanin komsulari kontrol edilir.
        for (int i = 0; i < BinaSayisi(); i++) {

            if (matris[mevcut][i] > 0 &&
                !ziyaretEdildi[i]) {

                // Ziyaret edilmeyen komsuya gecilir.
                DFSGez(i, ziyaretEdildi, sira);
            }
        }
    }

public:

    // Dijkstra algoritmasi:
    // Iki bina arasindaki en kisa mesafeyi bulur.
    void Dijkstra(int baslangic, int hedef) const {

        const int n = BinaSayisi();

        // Her binanin baslangic noktasina olan mesafesi.
        vector<int> mesafe(
            n,
            numeric_limits<int>::max()
        );

        // Ziyaret edilen binalari tutar.
        vector<bool> ziyaretEdildi(n, false);

        // En kisa rotada bir onceki binayi tutar.
        vector<int> onceki(n, -1);

        // Baslangic binasinin mesafesi sifirdir.
        mesafe[baslangic] = 0;

        // Tum binalar kontrol edilir.
        for (int sayac = 0; sayac < n; sayac++) {

            int enKucuk = -1;

            // Ziyaret edilmemis en yakin bina bulunur.
            for (int i = 0; i < n; i++) {

                if (!ziyaretEdildi[i] &&
                    (enKucuk == -1 ||
                        mesafe[i] < mesafe[enKucuk])) {

                    enKucuk = i;
                }
            }

            // Ulasilabilecek bina kalmadiysa dongu biter.
            if (enKucuk == -1 ||
                mesafe[enKucuk] == numeric_limits<int>::max()) {

                break;
            }

            // Secilen bina ziyaret edildi olarak isaretlenir.
            ziyaretEdildi[enKucuk] = true;

            // Secilen binanin komsulari kontrol edilir.
            for (int i = 0; i < n; i++) {

                if (matris[enKucuk][i] > 0 &&
                    !ziyaretEdildi[i]) {

                    // Yeni mesafe hesaplanir.
                    int yeniMesafe =
                        mesafe[enKucuk] + matris[enKucuk][i];

                    // Daha kisa yol bulunursa mesafe guncellenir.
                    if (yeniMesafe < mesafe[i]) {

                        mesafe[i] = yeniMesafe;

                        onceki[i] = enKucuk;
                    }
                }
            }
        }

        cout << "\n========== EN KISA ROTA ==========\n";

        // Hedef binaya ulasilip ulasilamadigi kontrol edilir.
        if (mesafe[hedef] == numeric_limits<int>::max()) {

            cout << "Hedef binaya ulasilamiyor.\n";

            return;
        }

        // Bulunan rotayi tutmak icin liste olusturulur.
        vector<int> rota;

        int konum = hedef;

        // Hedeften baslangica dogru onceki binalar bulunur.
        while (konum != -1) {

            rota.push_back(konum);

            konum = onceki[konum];
        }

        // Rota baslangictan hedefe dogru siralanir.
        reverse(rota.begin(), rota.end());

        cout << "Baslangic: " << binalar[baslangic] << '\n';

        cout << "Hedef: " << binalar[hedef] << '\n';

        cout << "\nIzlenecek rota:\n";

        for (size_t i = 0; i < rota.size(); i++) {

            cout << binalar[rota[i]];

            if (i < rota.size() - 1) {
                cout << " --> ";
            }
        }

        // Toplam mesafe ekrana yazdirilir.
        cout << "\nToplam mesafe: "
            << mesafe[hedef]
            << " metre\n";
    }

    // Iki bina arasindaki mevcut mesafeyi degistirir.
    void MesafeGuncelle(
        int bina1,
        int bina2,
        int yeniMesafe
    ) {

        // Bir binanin kendisine baglanmasi engellenir.
        if (bina1 == bina2) {

            cout << "Bir bina kendisiyle baglanamaz.\n";

            return;
        }

        // Mesafenin pozitif olmasi gerekir.
        if (yeniMesafe <= 0) {

            cout << "Mesafe sifirdan buyuk olmalidir.\n";

            return;
        }

        // Eski mesafe kaydedilir.
        int eskiMesafe = matris[bina1][bina2];

        // Yeni mesafe matrise kaydedilir.
        BaglantiEkle(bina1, bina2, yeniMesafe);

        cout << "\nMesafe guncellendi.\n";

        cout << binalar[bina1]
            << " - "
            << binalar[bina2]
            << '\n';

        cout << "Eski mesafe: "
            << eskiMesafe
            << " metre\n";

        cout << "Yeni mesafe: "
            << yeniMesafe
            << " metre\n";
    }
};

// Programin ana menusunu ekrana yazdirir.
void AnaMenu() {

    cout << "\n==========================================\n";

    cout << "             KAMPUS ROTA SISTEMI\n";

    cout << "==========================================\n";

    cout << "1 - Kampusteki binalari goster\n";

    cout << "2 - Komsuluk matrisini goster\n";

    cout << "3 - BFS algoritmasi\n";

    cout << "4 - DFS algoritmasi\n";

    cout << "5 - Dijkstra en kisa yol\n";

    cout << "6 - Binalar arasindaki mesafeyi guncelle\n";

    cout << "0 - Programdan cikis\n";

    cout << "==========================================\n";

    cout << "Seciminizi giriniz: ";
}

// Kullanicidan sayisal deger alir.
// Hatali giris yapildiginda tekrar sorar.
int SayisalGirisAl(const string& mesaj) {

    string giris;

    int sayi;

    while (true) {

        cout << mesaj;

        getline(cin, giris);

        stringstream ss(giris);

        char fazladanKarakter;

        if (ss >> sayi && !(ss >> fazladanKarakter)) {

            return sayi;
        }

        cout << "Hatali giris! Lutfen sayisal bir deger giriniz.\n";
    }
}

// Kullanicidan gecerli bir bina numarasi alir.
int BinaSec(const Kampus& kampus, const string& mesaj) {

    kampus.BinalariGoster();

    while (true) {

        int numara = SayisalGirisAl(mesaj);

        if (numara >= 0 &&
            numara < kampus.BinaSayisi()) {

            return numara;
        }

        cout << "Hatali bina numarasi! 0 ile "
            << kampus.BinaSayisi() - 1
            << " arasinda bir numara giriniz.\n";
    }
}

// Islem bittiginde ana menuye donmek icin Enter bekler.
void AnaMenuyeDon() {

    cout << "\n------------------------------------------\n";

    cout << "Ana menuye donmek icin Enter tusuna basiniz...";

    cout << "\n------------------------------------------";

    string bekle;

    getline(cin, bekle);
}

// Programin basladigi ana metot.
int main() {

    // Kampus sinifindan nesne olusturulur.
    Kampus kampus;

    int secim = -1;

    // Kullanici cikis secenegini secene kadar menu acik kalir.
    while (secim != 0) {

        AnaMenu();

        string giris;

        getline(cin, giris);

        stringstream ss(giris);

        char fazladanKarakter;

        // Girilen degerin sayisal olup olmadigi kontrol edilir.
        if (!(ss >> secim) || (ss >> fazladanKarakter)) {

            cout << "Lutfen sayisal bir secim yapiniz.\n";

            secim = -1;

            AnaMenuyeDon();

            continue;
        }

        // Kullanici secimine gore ilgili islem calistirilir.
        switch (secim) {

            // 1. Secenek: Binalari listeleme.
        case 1:

            kampus.BinalariGoster();

            AnaMenuyeDon();

            break;

            // 2. Secenek: Komsuluk matrisi.
        case 2:

            kampus.MatrisiGoster();

            AnaMenuyeDon();

            break;

            // 3. Secenek: BFS algoritmasi.
        case 3: {

            cout << "\nBFS ALGORITMASI\n";

            int bfsBaslangic = BinaSec(
                kampus,
                "Baslangic bina numarasini giriniz: "
            );

            kampus.BFS(bfsBaslangic);

            AnaMenuyeDon();

            break;
        }

              // 4. Secenek: DFS algoritmasi.
        case 4: {

            cout << "\nDFS ALGORITMASI\n";

            int dfsBaslangic = BinaSec(
                kampus,
                "Baslangic bina numarasini giriniz: "
            );

            kampus.DFS(dfsBaslangic);

            AnaMenuyeDon();

            break;
        }

              // 5. Secenek: Dijkstra algoritmasi.
        case 5: {

            cout << "\nDIJKSTRA ALGORITMASI\n";

            int baslangic = BinaSec(
                kampus,
                "Baslangic binasini seciniz: "
            );

            int hedef = BinaSec(
                kampus,
                "Hedef binayi seciniz: "
            );

            kampus.Dijkstra(baslangic, hedef);

            AnaMenuyeDon();

            break;
        }

              // 6. Secenek: Mesafe guncelleme.
        case 6: {

            cout << "\nMESAFE GUNCELLEME\n";

            int bina1 = BinaSec(
                kampus,
                "Birinci binayi seciniz: "
            );

            int bina2 = BinaSec(
                kampus,
                "Ikinci binayi seciniz: "
            );

            int yeniMesafe = SayisalGirisAl(
                "Yeni mesafeyi metre olarak giriniz: "
            );

            kampus.MesafeGuncelle(
                bina1,
                bina2,
                yeniMesafe
            );

            AnaMenuyeDon();

            break;
        }

              // 0. Secenek: Programdan cikis.
        case 0:

            cout << "\nProgramdan cikiliyor...\n";

            cout << "Kampus Rota Sistemi kapatildi.\n";

            break;

            // Gecersiz secim.
        default:

            cout << "Boyle bir secenek bulunmamaktadir.\n";

            secim = -1;

            AnaMenuyeDon();

            break;
        }
    }

    return 0;
}