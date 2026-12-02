
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
using namespace std;

// ==========================================
// DOGUS UNIVERSITESI - BLP 205
// MODUL 1 - KITAP KATALOGU VE DUYURULAR
// ==========================================

struct Kitap
{
    int id;
    string ad;
    string yazar;
    int sayfaSayisi;

    Kitap* next;
    Kitap* prev;
};

struct Duyuru
{
    string metin;
    Duyuru* next;
};

Kitap* head = nullptr;
Kitap* tail = nullptr;

Duyuru* duyuruHead = nullptr;
Duyuru* duyuruTail = nullptr;

const string KITAP_DOSYASI = "kitaplar_v2.txt";
const string DUYURU_DOSYASI = "duyurular.txt";

struct GirisSonu {};

// ==========================================
// GUVENLI VERI GIRISI
// ==========================================

bool tamSayiMi(const string& metin, int& sayi)
{
    stringstream ss(metin);
    char fazla;

    return (ss >> sayi) && !(ss >> fazla);
}

int sayiAl(string mesaj)
{
    string satir;
    int sayi;

    while (true)
    {
        cout << mesaj;

        if (!getline(cin, satir))
            throw GirisSonu();

        if (tamSayiMi(satir, sayi))
            return sayi;

        cout << "Hatali giris! Tam sayi giriniz.\n";
    }
}

string metinAl(string mesaj)
{
    string metin;

    while (true)
    {
        cout << mesaj;

        if (!getline(cin, metin))
            throw GirisSonu();

        if (metin.find_first_not_of(" \t\r") != string::npos
            && metin.find('|') == string::npos)
        {
            return metin;
        }

        cout << "Bos metin veya | karakteri kullanilamaz.\n";
    }
}

// ==========================================
// ID ILE KITAP BULMA
// ==========================================

Kitap* kitapBul(int id)
{
    Kitap* gecici = head;

    while (gecici != nullptr)
    {
        if (gecici->id == id)
            return gecici;

        gecici = gecici->next;
    }

    return nullptr;
}

// ==========================================
// KITAPLARI DOSYAYA KAYDETME
// ==========================================

bool dosyayaKaydet()
{
    ofstream dosya(KITAP_DOSYASI);

    if (!dosya.is_open())
    {
        cout << "[HATA] Kitap dosyasi acilamadi!\n";
        return false;
    }

    Kitap* gecici = head;

    while (gecici != nullptr)
    {
        dosya << gecici->id << "|"
            << gecici->ad << "|"
            << gecici->yazar << "|"
            << gecici->sayfaSayisi << "\n";

        gecici = gecici->next;
    }

    dosya.close();

    if (dosya.fail())
    {
        cout << "[HATA] Dosyaya yazilamadi!\n";
        return false;
    }

    cout << "[OK] Kitaplar kaydedildi.\n";
    return true;
}

// ==========================================
// DUYURULARI DOSYAYA KAYDETME
// ==========================================

bool duyurulariKaydet()
{
    ofstream dosya(DUYURU_DOSYASI);

    if (!dosya.is_open())
    {
        cout << "[HATA] Duyuru dosyasi acilamadi!\n";
        return false;
    }

    if (duyuruHead != nullptr)
    {
        Duyuru* gecici = duyuruHead;

        do
        {
            dosya << gecici->metin << "\n";
            gecici = gecici->next;

        } while (gecici != duyuruHead);
    }

    dosya.close();

    if (dosya.fail())
    {
        cout << "[HATA] Duyurular kaydedilemedi!\n";
        return false;
    }

    cout << "[OK] Duyurular kaydedildi.\n";
    return true;
}

// ==========================================
// YENI KITAP OLUSTURMA
// ==========================================

Kitap* kitapOlustur()
{
    int id = sayiAl("Kitap ID: ");

    if (id <= 0)
    {
        cout << "ID pozitif olmalidir.\n";
        return nullptr;
    }

    if (kitapBul(id) != nullptr)
    {
        cout << "Bu ID zaten kullaniliyor!\n";
        return nullptr;
    }

    string ad = metinAl("Kitap adi: ");
    string yazar = metinAl("Yazar adi: ");

    int sayfa = sayiAl("Sayfa sayisi: ");

    if (sayfa <= 0)
    {
        cout << "Sayfa sayisi pozitif olmalidir.\n";
        return nullptr;
    }

    Kitap* yeni = new Kitap;

    yeni->id = id;
    yeni->ad = ad;
    yeni->yazar = yazar;
    yeni->sayfaSayisi = sayfa;
    yeni->next = nullptr;
    yeni->prev = nullptr;

    return yeni;
}

// ==========================================
// BASA KITAP EKLEME
// ==========================================

void basaEkle()
{
    Kitap* yeni = kitapOlustur();

    if (yeni == nullptr)
        return;

    if (head == nullptr)
    {
        head = yeni;
        tail = yeni;
    }
    else
    {
        yeni->next = head;
        head->prev = yeni;
        head = yeni;
    }

    cout << "[OK] Kitap basa eklendi.\n";

    dosyayaKaydet();
}

// ==========================================
// SONA KITAP EKLEME
// ==========================================

void sonaEkle()
{
    Kitap* yeni = kitapOlustur();

    if (yeni == nullptr)
        return;

    if (tail == nullptr)
    {
        head = yeni;
        tail = yeni;
    }
    else
    {
        tail->next = yeni;
        yeni->prev = tail;
        tail = yeni;
    }

    cout << "[OK] Kitap sona eklendi.\n";

    dosyayaKaydet();
}

// ==========================================
// ARAYA KITAP EKLEME
// ==========================================

void arayaEkle()
{
    if (head == nullptr)
    {
        cout << "Kitap listesi bos.\n";
        return;
    }

    int hedefID = sayiAl("Hangi ID oncesine eklensin: ");

    Kitap* hedef = kitapBul(hedefID);

    if (hedef == nullptr)
    {
        cout << "Hedef kitap bulunamadi.\n";
        return;
    }

    Kitap* yeni = kitapOlustur();

    if (yeni == nullptr)
        return;

    yeni->next = hedef;
    yeni->prev = hedef->prev;

    if (hedef->prev != nullptr)
    {
        hedef->prev->next = yeni;
    }
    else
    {
        head = yeni;
    }

    hedef->prev = yeni;

    cout << "[OK] Kitap araya eklendi.\n";

    dosyayaKaydet();
}

// ==========================================
// ID ILE KITAP SILME
// ==========================================

void kitapSil()
{
    if (head == nullptr)
    {
        cout << "Kitap listesi bos.\n";
        return;
    }

    int id = sayiAl("Silinecek kitap ID: ");

    Kitap* silinecek = kitapBul(id);

    if (silinecek == nullptr)
    {
        cout << "Kitap bulunamadi.\n";
        return;
    }

    if (silinecek->prev != nullptr)
    {
        silinecek->prev->next = silinecek->next;
    }
    else
    {
        head = silinecek->next;
    }

    if (silinecek->next != nullptr)
    {
        silinecek->next->prev = silinecek->prev;
    }
    else
    {
        tail = silinecek->prev;
    }

    delete silinecek;

    cout << "[OK] Kitap silindi.\n";

    dosyayaKaydet();
}

// ==========================================
// KITAP BILGILERINI YAZDIRMA
// ==========================================

void kitapYazdir(Kitap* kitap)
{
    cout << "ID    : " << kitap->id << "\n";
    cout << "Kitap : " << kitap->ad << "\n";
    cout << "Yazar : " << kitap->yazar << "\n";
    cout << "Sayfa : " << kitap->sayfaSayisi << "\n";
    cout << "--------------------------------\n";
}

// ==========================================
// ILERI LISTELEME
// ==========================================

void ileriListele()
{
    if (head == nullptr)
    {
        cout << "Kitap listesi bos.\n";
        return;
    }

    Kitap* gecici = head;

    cout << "\n--- ILERI KITAP LISTESI ---\n";

    while (gecici != nullptr)
    {
        kitapYazdir(gecici);
        gecici = gecici->next;
    }
}

// ==========================================
// GERI LISTELEME
// ==========================================

void geriListele()
{
    if (tail == nullptr)
    {
        cout << "Kitap listesi bos.\n";
        return;
    }

    Kitap* gecici = tail;

    cout << "\n--- GERI KITAP LISTESI ---\n";

    while (gecici != nullptr)
    {
        kitapYazdir(gecici);
        gecici = gecici->prev;
    }
}

// ==========================================
// KATALOG ISTATISTIKLERI
// ==========================================

void katalogIstatistikleri()
{
    if (head == nullptr)
    {
        cout << "Kitap listesi bos.\n";
        return;
    }

    int toplamKitap = 0;
    long long toplamSayfa = 0;

    Kitap* enAz = head;
    Kitap* enCok = head;
    Kitap* gecici = head;

    while (gecici != nullptr)
    {
        toplamKitap++;
        toplamSayfa += gecici->sayfaSayisi;

        if (gecici->sayfaSayisi < enAz->sayfaSayisi)
            enAz = gecici;

        if (gecici->sayfaSayisi > enCok->sayfaSayisi)
            enCok = gecici;

        gecici = gecici->next;
    }

    double ortalama =
        static_cast<double>(toplamSayfa) / toplamKitap;

    cout << "\n========== KATALOG ANALIZI ==========\n";

    cout << "Toplam kitap : " << toplamKitap << "\n";
    cout << "Toplam sayfa : " << toplamSayfa << "\n";

    cout << fixed << setprecision(2);
    cout << "Ortalama     : " << ortalama << "\n";

    cout << "En az sayfali kitap: "
        << enAz->ad << " ("
        << enAz->sayfaSayisi << " sayfa)\n";

    cout << "En cok sayfali kitap: "
        << enCok->ad << " ("
        << enCok->sayfaSayisi << " sayfa)\n";

    int esik = sayiAl("\nSayfa filtre esigi: ");

    if (esik < 0)
    {
        cout << "Esik negatif olamaz.\n";
        return;
    }

    cout << "\n--- " << esik
        << " SAYFADAN UZUN KITAPLAR ---\n";

    gecici = head;
    bool bulundu = false;

    while (gecici != nullptr)
    {
        if (gecici->sayfaSayisi > esik)
        {
            kitapYazdir(gecici);
            bulundu = true;
        }

        gecici = gecici->next;
    }

    if (!bulundu)
        cout << "Uygun kitap bulunamadi.\n";
}

// ==========================================
// DAIRESEL LISTEYE DUYURU EKLEME
// ==========================================

void duyuruDugumuEkle(string metin)
{
    Duyuru* yeni = new Duyuru;

    yeni->metin = metin;

    if (duyuruHead == nullptr)
    {
        duyuruHead = yeni;
        duyuruTail = yeni;
        yeni->next = yeni;
    }
    else
    {
        duyuruTail->next = yeni;
        yeni->next = duyuruHead;
        duyuruTail = yeni;
    }
}

void duyuruEkle()
{
    string metin = metinAl("Duyuru metni: ");

    duyuruDugumuEkle(metin);

    cout << "[OK] Duyuru eklendi.\n";

    duyurulariKaydet();
}

// ==========================================
// DUYURULARI LISTELEME
// ==========================================

void duyurulariListele()
{
    if (duyuruHead == nullptr)
    {
        cout << "Duyuru bulunmuyor.\n";
        return;
    }

    Duyuru* gecici = duyuruHead;
    int sira = 1;

    cout << "\n========== DUYURU PANOSU ==========\n";

    do
    {
        cout << sira << ". "
            << gecici->metin << "\n";

        sira++;
        gecici = gecici->next;

    } while (gecici != duyuruHead);

    cout << "===================================\n";
}

// ==========================================
// DOGRUDAN LISTEYE KITAP EKLEME
// ==========================================

void kitapDugumuEkle(int id, string ad,
    string yazar, int sayfa)
{
    Kitap* yeni = new Kitap;

    yeni->id = id;
    yeni->ad = ad;
    yeni->yazar = yazar;
    yeni->sayfaSayisi = sayfa;

    yeni->next = nullptr;
    yeni->prev = tail;

    if (head == nullptr)
    {
        head = yeni;
        tail = yeni;
    }
    else
    {
        tail->next = yeni;
        tail = yeni;
    }
}

// ==========================================
// DOSYA SATIRINI AYRISTIRMA
// ==========================================

bool kitapSatiriOku(string satir, int& id,
    string& ad, string& yazar,
    int& sayfa)
{
    stringstream ss(satir);

    string idMetni;
    string sayfaMetni;

    if (!getline(ss, idMetni, '|') ||
        !getline(ss, ad, '|') ||
        !getline(ss, yazar, '|') ||
        !getline(ss, sayfaMetni))
    {
        return false;
    }

    if (!tamSayiMi(idMetni, id) ||
        !tamSayiMi(sayfaMetni, sayfa))
    {
        return false;
    }

    if (id <= 0 || sayfa <= 0 ||
        ad.find_first_not_of(" \t\r") == string::npos ||
        yazar.find_first_not_of(" \t\r") == string::npos)
    {
        return false;
    }

    return true;
}

// ==========================================
// DOSYADAN KITAPLARI EKRANA YAZDIRMA
// ==========================================

void dosyadanOku()
{
    ifstream dosya(KITAP_DOSYASI);

    if (!dosya.is_open())
    {
        cout << "Kitap dosyasi bulunamadi.\n";
        return;
    }

    string satir;
    bool kayitVar = false;

    cout << "\n========== KAYITLI KITAPLAR ==========\n";

    while (getline(dosya, satir))
    {
        int id;
        int sayfa;
        string ad;
        string yazar;

        if (kitapSatiriOku(satir, id, ad, yazar, sayfa))
        {
            cout << "ID    : " << id << "\n";
            cout << "Kitap : " << ad << "\n";
            cout << "Yazar : " << yazar << "\n";
            cout << "Sayfa : " << sayfa << "\n";
            cout << "--------------------------------\n";

            kayitVar = true;
        }
        else
        {
            cout << "Hatali kayit satiri atlandi.\n";
        }
    }

    if (!kayitVar)
        cout << "Dosyada kitap bulunmuyor.\n";

    dosya.close();
}

// ==========================================
// ORNEK KITAPLAR
// ==========================================


void ornekKitaplariYukle()
{
    kitapDugumuEkle(101, "Nutuk", "Mustafa Kemal Ataturk", 600);
    kitapDugumuEkle(102, "1984", "George Orwell", 352);
    kitapDugumuEkle(103, "Sefiller", "Victor Hugo", 500);
    kitapDugumuEkle(104, "Suc ve Ceza", "Dostoyevski", 687);
    kitapDugumuEkle(105, "Kucuk Prens", "Antoine de Saint-Exupery", 112);
    kitapDugumuEkle(106, "Kurk Mantolu Madonna", "Sabahattin Ali", 160);
    kitapDugumuEkle(107, "Kuyucakli Yusuf", "Sabahattin Ali", 220);
    kitapDugumuEkle(108, "Calikusu", "Resat Nuri Guntekin", 384);
    kitapDugumuEkle(109, "Ince Memed", "Yasar Kemal", 436);
    kitapDugumuEkle(110, "Tutunamayanlar", "Oguz Atay", 724);
    kitapDugumuEkle(111, "Hayvan Ciftligi", "George Orwell", 152);
    kitapDugumuEkle(112, "Satranc", "Stefan Zweig", 96);
    kitapDugumuEkle(113, "Donusum", "Franz Kafka", 80);
    kitapDugumuEkle(114, "Simyaci", "Paulo Coelho", 184);
    kitapDugumuEkle(115, "Savas ve Baris", "Lev Tolstoy", 1225);
    kitapDugumuEkle(116, "Anna Karenina", "Lev Tolstoy", 864);
    kitapDugumuEkle(117, "Fareler ve Insanlar", "John Steinbeck", 128);
    kitapDugumuEkle(118, "Beyaz Dis", "Jack London", 256);
    kitapDugumuEkle(119, "Martin Eden", "Jack London", 520);
    kitapDugumuEkle(120, "Robinson Crusoe", "Daniel Defoe", 320);
    kitapDugumuEkle(121, "Monte Kristo Kontu", "Alexandre Dumas", 1552);
    kitapDugumuEkle(122, "Uc Silahsorler", "Alexandre Dumas", 640);
    kitapDugumuEkle(123, "Don Kisot", "Miguel de Cervantes", 1024);
    kitapDugumuEkle(124, "Seker Portakali", "Jose Mauro de Vasconcelos", 184);
    kitapDugumuEkle(125, "Yabanci", "Albert Camus", 112);
    kitapDugumuEkle(126, "Yaban", "Yakup Kadri Karaosmanoglu", 216);
    kitapDugumuEkle(127, "Ask-i Memnu", "Halit Ziya Usakligil", 400);
    kitapDugumuEkle(128, "Eylul", "Mehmet Rauf", 288);
    kitapDugumuEkle(129, "Sinekli Bakkal", "Halide Edip Adivar", 448);
    kitapDugumuEkle(130, "Saatleri Ayarlama Enstitusu", "Ahmet Hamdi Tanpinar", 400);
}


// ==========================================
// ORNEK DUYURULAR
// ==========================================

void ornekDuyurulariYukle()
{
    duyuruDugumuEkle(
        "Kutuphane hafta ici 09.00 - 18.00 aciktir.");

    duyuruDugumuEkle(
        "Odunc kitap suresi 15 gundur.");

    duyuruDugumuEkle(
        "Final haftasinda sessiz calisma alanlari kullanilabilir.");
}

// ==========================================
// BASLANGICTA KITAPLARI YUKLEME
// ==========================================

void kitaplariYukle()
{
    ifstream dosya(KITAP_DOSYASI);

    // Dosya yoksa ilk kurulum verilerini olustur
    if (!dosya.is_open())
    {
        cout << "[BILGI] Kitap dosyasi acilamadi.\n";
        cout << "Ornek veriler kullanilsin mi? (1: Evet, 0: Hayir): ";

        if (sayiAl("") == 1)
        {
            ornekKitaplariYukle();
            dosyayaKaydet();
        }

        return;
    }

    string satir;
    int sayac = 0;

    while (getline(dosya, satir))
    {
        int id;
        int sayfa;
        string ad;
        string yazar;

        if (kitapSatiriOku(satir, id, ad, yazar, sayfa)
            && kitapBul(id) == nullptr)
        {
            kitapDugumuEkle(id, ad, yazar, sayfa);
            sayac++;
        }
        else
        {
            cout << "[UYARI] Hatali veya tekrar eden kayit atlandi.\n";
        }
    }

    dosya.close();

    cout << "[OK] " << sayac
        << " kayitli kitap yuklendi.\n";
}

// ==========================================
// BASLANGICTA DUYURULARI YUKLEME
// ==========================================

void duyurulariYukle()
{
    ifstream dosya(DUYURU_DOSYASI);

    if (!dosya.is_open())
    {
        cout << "[BILGI] Duyuru dosyasi acilamadi.\n";

        if (sayiAl("Ornek duyurular yuklensin mi? (1/0): ") == 1)
        {
            ornekDuyurulariYukle();
            duyurulariKaydet();
        }

        return;
    }

    string satir;
    int sayac = 0;

    while (getline(dosya, satir))
    {
        if (satir.find_first_not_of(" \t\r") != string::npos)
        {
            duyuruDugumuEkle(satir);
            sayac++;
        }
    }

    dosya.close();

    cout << "[OK] " << sayac
        << " kayitli duyuru yuklendi.\n";
}

// ==========================================
// BELLEK TEMIZLEME
// ==========================================

void bellekTemizle()
{
    // Kitap dugumlerini temizle
    while (head != nullptr)
    {
        Kitap* silinecek = head;

        head = head->next;

        delete silinecek;
    }

    tail = nullptr;

    // Dairesel duyuru baglantisini kes
    if (duyuruHead != nullptr)
    {
        duyuruTail->next = nullptr;

        while (duyuruHead != nullptr)
        {
            Duyuru* silinecek = duyuruHead;

            duyuruHead = duyuruHead->next;

            delete silinecek;
        }
    }

    duyuruTail = nullptr;

    cout << "[OK] Dinamik bellek temizlendi.\n";
}

// ==========================================
// MODUL 1 MENUSU
// ==========================================

void modul1Menu()
{
    int secim;

    do
    {
        cout << "\n";
        cout << "==========================================\n";
        cout << "       DOGUS UNIVERSITESI - BLP 205\n";
        cout << "       KAMPUS KUTUPHANE OTOMASYONU\n";
        cout << "       MODUL 1 - KITAP VE DUYURULAR\n";
        cout << "==========================================\n";

        cout << "1.  Kitap basa ekle\n";
        cout << "2.  Kitap sona ekle\n";
        cout << "3.  Kitap araya ekle\n";
        cout << "4.  Kitap sil\n";
        cout << "5.  Kitaplari ileri listele\n";
        cout << "6.  Kitaplari geri listele\n";
        cout << "7.  Katalog istatistikleri\n";
        cout << "8.  Duyuru ekle\n";
        cout << "9.  Duyurulari listele\n";
        cout << "10. Katalogu dosyaya kaydet\n";
        cout << "11. Dosyadan katalogu oku\n";
        cout << "0.  Cikis\n";

        cout << "==========================================\n";
        cout << " Otomatik kayit sistemi aktif\n";
        cout << "==========================================\n";

        secim = sayiAl("Seciminiz: ");

        switch (secim)
        {
        case 1:
            basaEkle();
            break;

        case 2:
            sonaEkle();
            break;

        case 3:
            arayaEkle();
            break;

        case 4:
            kitapSil();
            break;

        case 5:
            ileriListele();
            break;

        case 6:
            geriListele();
            break;

        case 7:
            katalogIstatistikleri();
            break;

        case 8:
            duyuruEkle();
            break;

        case 9:
            duyurulariListele();
            break;

        case 10:
            dosyayaKaydet();
            break;

        case 11:
            dosyadanOku();
            break;

        case 0:
            cout << "\nModul 1 kapatiliyor...\n";
            break;

        default:
            cout << "Gecersiz secim!\n";
        }

        if (secim != 0)
        {
            cout << "\nDevam etmek icin Enter'a basiniz...";

            string bekle;

            if (!getline(cin, bekle))
                throw GirisSonu();
        }

    } while (secim != 0);
}

// ==========================================
// ANA PROGRAM
// ==========================================

int main()
{
    cout << "==========================================\n";
    cout << " KUTUPHANE OTOMASYONU BASLATILIYOR...\n";
    cout << "==========================================\n";

    try
    {
        // Kayitli verileri dosyalardan yukle
        kitaplariYukle();
        duyurulariYukle();

        // Kullanici menusunu baslat
        modul1Menu();
    }
    catch (const GirisSonu&)
    {
        cout << "\nGiris sonlandi.\n";
    }

    // Dinamik bellegi temizle
    bellekTemizle();

    cout << "\nProgram kapatildi.\n";

    return 0;
}
