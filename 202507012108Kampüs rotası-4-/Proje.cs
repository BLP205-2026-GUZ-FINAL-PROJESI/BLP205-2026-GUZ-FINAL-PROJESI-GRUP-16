
using System;
using System.Collections.Generic;
using System.Text;

namespace KampusRotaSistemi
{
   
    class Kampus
    {
        // Kampuste bulunan binalarin isimleri
        private string[] binalar =
        {
            "Rektorluk",
            "Kutuphane",
            "Muhendislik Fakultesi",
            "Yemekhane",
            "Spor Salonu",
            "Egitim Fakultesi"
        };

        // Binalar arasindaki mesafeleri tutan matris
        private int[,] matris;

        // Kurucu metot: Program basladiginda
        // binalar arasindaki baglantilari olusturur.
        public Kampus()
        {
            matris = new int[binalar.Length, binalar.Length];

            // Binalar arasindaki ornek mesafeler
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
        public int BinaSayisi()
        {
            return binalar.Length;
        }

        // Verilen numaraya ait bina ismini dondurur.
        public string BinaAdi(int numara)
        {
            return binalar[numara];
        }

        // Iki bina arasindaki mesafeyi matrise kaydeder.
        // Kampus cift yonlu oldugu icin iki hucreye de yazilir.
        public void BaglantiEkle(int bina1, int bina2, int mesafe)
        {
            matris[bina1, bina2] = mesafe;
            matris[bina2, bina1] = mesafe;
        }

        // Kampusteki butun binalari numaralariyla listeler.
        public void BinalariGoster()
        {
            Console.WriteLine("\n========== KAMPUS BINAlARI ==========");

            for (int i = 0; i < binalar.Length; i++)
            {
                Console.WriteLine("[" + i + "] " + binalar[i]);
            }

            Console.WriteLine("=====================================");
        }

        // Komşuluk matrisi ekrana yazdirilir.
        // Sifir olan hucrelerde iki bina arasinda
        // dogrudan bir baglanti bulunmamaktadir.
        public void MatrisiGoster()
        {
            Console.WriteLine("\n========== KOMŞULUK MATRISI ==========");

            Console.Write("       ");

            // Sutun numaralarini yazdirir.
            for (int i = 0; i < binalar.Length; i++)
            {
                Console.Write(i.ToString().PadLeft(5));
            }

            Console.WriteLine();

            // Matrisin tum elemanlarini ekrana yazdirir.
            for (int i = 0; i < binalar.Length; i++)
            {
                Console.Write(i.ToString().PadLeft(5) + "  ");

                for (int j = 0; j < binalar.Length; j++)
                {
                    Console.Write(matris[i, j].ToString().PadLeft(5));
                }

                Console.WriteLine();
            }

            Console.WriteLine("\n0 = Baglanti yok.");
            Console.WriteLine("Diger sayilar mesafeyi metre olarak gosterir.");
        }

        // BFS: Genislik oncelikli arama algoritmasi.
        // Bu algoritmada Queue (Kuyruk) kullanilir.
        // Once baslangic dugumunun komsulari ziyaret edilir.
        public void BFS(int baslangic)
        {
            bool[] ziyaretEdildi = new bool[binalar.Length];

            Queue<int> kuyruk = new Queue<int>();

            // Baslangic binasi ziyaret edildi olarak isaretlenir.
            ziyaretEdildi[baslangic] = true;

            // Baslangic binasi kuyruga eklenir.
            kuyruk.Enqueue(baslangic);

            int sira = 1;

            Console.WriteLine("\n========== BFS ALGORITMASI ==========");

            // Kuyruk bosalana kadar islem devam eder.
            while (kuyruk.Count > 0)
            {
                // Kuyruktaki ilk eleman alinir.
                int mevcut = kuyruk.Dequeue();

                Console.WriteLine(sira + ". " + binalar[mevcut]);

                sira++;

                // Mevcut binanin komsulari kontrol edilir.
                for (int i = 0; i < binalar.Length; i++)
                {
                    // Baglanti varsa ve bina daha once ziyaret edilmemisse
                    if (matris[mevcut, i] > 0 &&
                        !ziyaretEdildi[i])
                    {
                        // Bina ziyaret edildi olarak isaretlenir.
                        ziyaretEdildi[i] = true;

                        // Kuyruga eklenir.
                        kuyruk.Enqueue(i);
                    }
                }
            }

            Console.WriteLine("BFS islemi tamamlandi.");
        }

        // DFS: Derinlik oncelikli arama algoritmasi.
        // Bu algoritmada ozyinelemeli metot kullanilir.
        // Bir yol boyunca ilerleyebildigi kadar ilerler.
        public void DFS(int baslangic)
        {
            bool[] ziyaretEdildi = new bool[binalar.Length];

            int sira = 1;

            Console.WriteLine("\n========== DFS ALGORITMASI ==========");

            // DFS islemini baslatir.
            DFSGez(baslangic, ziyaretEdildi, ref sira);

            Console.WriteLine("DFS islemi tamamlandi.");
        }

        // DFS algoritmasinin tekrarli olarak calisan metodu.
        private void DFSGez(
            int mevcut,
            bool[] ziyaretEdildi,
            ref int sira)
        {
            // Bulunulan bina ziyaret edildi olarak isaretlenir.
            ziyaretEdildi[mevcut] = true;

            Console.WriteLine(sira + ". " + binalar[mevcut]);

            sira++;

            // Bulunulan binanin komsulari kontrol edilir.
            for (int i = 0; i < binalar.Length; i++)
            {
                if (matris[mevcut, i] > 0 &&
                    !ziyaretEdildi[i])
                {
                    // Ziyaret edilmeyen komsuya gecilir.
                    DFSGez(i, ziyaretEdildi, ref sira);
                }
            }
        }

        // Dijkstra algoritmasi:
        // Iki bina arasindaki en kisa mesafeyi bulur.
        public void Dijkstra(int baslangic, int hedef)
        {
            int n = binalar.Length;

            // Her binanin baslangic noktasina olan mesafesi
            int[] mesafe = new int[n];

            // Ziyaret edilen binalari tutar.
            bool[] ziyaretEdildi = new bool[n];

            // En kisa rotada bir onceki binayi tutar.
            int[] onceki = new int[n];

            // Baslangic degerleri atanir.
            for (int i = 0; i < n; i++)
            {
                mesafe[i] = int.MaxValue;
                onceki[i] = -1;
            }

            // Baslangic binasinin mesafesi sifirdir.
            mesafe[baslangic] = 0;

            // Tum binalar kontrol edilir.
            for (int sayac = 0; sayac < n; sayac++)
            {
                int enKucuk = -1;

                // Ziyaret edilmemis en yakin bina bulunur.
                for (int i = 0; i < n; i++)
                {
                    if (!ziyaretEdildi[i] &&
                        (enKucuk == -1 ||
                         mesafe[i] < mesafe[enKucuk]))
                    {
                        enKucuk = i;
                    }
                }

                // Ulasilabilecek bina kalmadiysa dongu biter.
                if (enKucuk == -1 ||
                    mesafe[enKucuk] == int.MaxValue)
                {
                    break;
                }

                // Secilen bina ziyaret edildi olarak isaretlenir.
                ziyaretEdildi[enKucuk] = true;

                // Secilen binanin komsulari kontrol edilir.
                for (int i = 0; i < n; i++)
                {
                    if (matris[enKucuk, i] > 0 &&
                        !ziyaretEdildi[i])
                    {
                        // Yeni mesafe hesaplanir.
                        int yeniMesafe =
                            mesafe[enKucuk] + matris[enKucuk, i];

                        // Daha kisa bir yol bulunursa mesafe guncellenir.
                        if (yeniMesafe < mesafe[i])
                        {
                            mesafe[i] = yeniMesafe;
                            onceki[i] = enKucuk;
                        }
                    }
                }
            }

            Console.WriteLine("\n========== EN KISA ROTA ==========");

            // Hedef binaya ulasilip ulasilamadigi kontrol edilir.
            if (mesafe[hedef] == int.MaxValue)
            {
                Console.WriteLine("Hedef binaya ulasilamiyor.");
                return;
            }

            // Bulunan rotayi tutmak icin liste olusturulur.
            List<int> rota = new List<int>();

            int konum = hedef;

            // Hedeften baslangica dogru onceki binalar bulunur.
            while (konum != -1)
            {
                rota.Add(konum);
                konum = onceki[konum];
            }

            // Rota baslangictan hedefe dogru siralanir.
            rota.Reverse();

            Console.WriteLine("Baslangic: " + binalar[baslangic]);
            Console.WriteLine("Hedef: " + binalar[hedef]);

            Console.WriteLine("\nIzlenecek rota:");

            for (int i = 0; i < rota.Count; i++)
            {
                Console.Write(binalar[rota[i]]);

                if (i < rota.Count - 1)
                {
                    Console.Write(" --> ");
                }
            }

            // Toplam mesafe ekrana yazdirilir.
            Console.WriteLine("\nToplam mesafe: " +
                              mesafe[hedef] + " metre");
        }

        // Iki bina arasindaki mevcut mesafeyi degistirir.
        public void MesafeGuncelle(
            int bina1,
            int bina2,
            int yeniMesafe)
        {
            // Bir binanin kendisine baglanmasi engellenir.
            if (bina1 == bina2)
            {
                Console.WriteLine("Bir bina kendisiyle baglanamaz.");
                return;
            }

            // Mesafenin pozitif olmasi gerekir.
            if (yeniMesafe <= 0)
            {
                Console.WriteLine("Mesafe sifirdan buyuk olmalidir.");
                return;
            }

            // Yeni mesafe matrise kaydedilir.
            int eskiMesafe = matris[bina1, bina2];

            BaglantiEkle(bina1, bina2, yeniMesafe);

            Console.WriteLine("\nMesafe guncellendi.");

            Console.WriteLine(
                binalar[bina1] + " - " + binalar[bina2]);

            Console.WriteLine("Eski mesafe: " + eskiMesafe + " metre");
            Console.WriteLine("Yeni mesafe: " + yeniMesafe + " metre");
        }
    }

    // Programin basladigi ana sinif.
    class Program
    {
        // Ana menu ekrana yazdirilir.
        static void AnaMenu()
        {
            Console.WriteLine("\n==========================================");
            Console.WriteLine("             KAMPUS ROTA SISTEMI");
            Console.WriteLine("==========================================");

            Console.WriteLine("1 - Kampusteki binalari goster");
            Console.WriteLine("2 - Komşuluk matrisini goster");
            Console.WriteLine("3 - BFS algoritmasi");
            Console.WriteLine("4 - DFS algoritmasi");
            Console.WriteLine("5 - Dijkstra en kisa yol");
            Console.WriteLine("6 - Binalar arasindaki mesafeyi guncelle");
            Console.WriteLine("0 - Programdan cikis");

            Console.WriteLine("==========================================");
            Console.Write("Seciminizi giriniz: ");
        }

        // Kullanicidan gecerli bir bina numarasi alir.
        static int BinaSec(Kampus kampus, string mesaj)
        {
            kampus.BinalariGoster();

            int numara;

            while (true)
            {
                Console.Write(mesaj);

                if (int.TryParse(Console.ReadLine(), out numara))
                {
                    if (numara >= 0 &&
                        numara < kampus.BinaSayisi())
                    {
                        return numara;
                    }
                }

                Console.WriteLine("Hatali numara! Tekrar giriniz.");
            }
        }

        // Islem bittiginde kullanicinin bir tusa basmasini bekler.
        static void AnaMenuyeDon()
        {
            Console.WriteLine("\n------------------------------------------");
            Console.WriteLine("Ana menuye donmek icin bir tusa basiniz...");
            Console.WriteLine("------------------------------------------");

            Console.ReadKey(true);
        }

        // Programin calismaya basladigi ana metot.
        static void Main(string[] args)
        {
            Console.OutputEncoding = Encoding.UTF8;

            // Kampus sinifindan nesne olusturulur.
            Kampus kampus = new Kampus();

            int secim = -1;

            // Kullanici cikis secenegini secene kadar menu acik kalir.
            while (secim != 0)
            {
                AnaMenu();

                string giris = Console.ReadLine();

                // Girilen deger sayi degilse hata verilir.
                if (!int.TryParse(giris, out secim))
                {
                    Console.WriteLine("Lutfen sayisal bir secim yapiniz.");

                    secim = -1;

                    AnaMenuyeDon();

                    continue;
                }

                // Kullanici secimine gore ilgili islem calistirilir.
                switch (secim)
                {
                    // 1. Secenek: Binalari listeleme
                    case 1:

                        kampus.BinalariGoster();

                        AnaMenuyeDon();

                        break;

                    // 2. Secenek: Komşuluk matrisi
                    case 2:

                        kampus.MatrisiGoster();

                        AnaMenuyeDon();

                        break;

                    // 3. Secenek: BFS algoritmasi
                    case 3:

                        Console.WriteLine("\nBFS ALGORITMASI");

                        int bfsBaslangic = BinaSec(
                            kampus,
                            "Baslangic bina numarasini giriniz: ");

                        kampus.BFS(bfsBaslangic);

                        AnaMenuyeDon();

                        break;

                    // 4. Secenek: DFS algoritmasi
                    case 4:

                        Console.WriteLine("\nDFS ALGORITMASI");

                        int dfsBaslangic = BinaSec(
                            kampus,
                            "Baslangic bina numarasini giriniz: ");

                        kampus.DFS(dfsBaslangic);

                        AnaMenuyeDon();

                        break;

                    // 5. Secenek: Dijkstra algoritmasi
                    case 5:

                        Console.WriteLine("\nDIJKSTRA ALGORITMASI");

                        int baslangic = BinaSec(
                            kampus,
                            "Baslangic binasini seciniz: ");

                        int hedef = BinaSec(
                            kampus,
                            "Hedef binayi seciniz: ");

                        kampus.Dijkstra(baslangic, hedef);

                        AnaMenuyeDon();

                        break;

                    // 6. Secenek: Mesafe guncelleme
                    case 6:

                        Console.WriteLine("\nMESAFE GUNCELLEME");

                        int bina1 = BinaSec(
                            kampus,
                            "Birinci binayi seciniz: ");

                        int bina2 = BinaSec(
                            kampus,
                            "Ikinci binayi seciniz: ");

                        Console.Write("Yeni mesafeyi metre olarak giriniz: ");

                        if (int.TryParse(Console.ReadLine(), out int yeniMesafe))
                        {
                            kampus.MesafeGuncelle(
                                bina1,
                                bina2,
                                yeniMesafe);
                        }
                        else
                        {
                            Console.WriteLine("Hatali mesafe girdiniz.");
                        }

                        AnaMenuyeDon();

                        break;

                    // 0. Secenek: Programdan cikis
                    case 0:

                        Console.WriteLine("\nProgramdan cikiliyor...");
                        Console.WriteLine("Kampus Rota Sistemi kapatildi.");

                        break;

                    // Gecersiz secim
                    default:

                        Console.WriteLine("Boyle bir secenek bulunmamaktadir.");

                        secim = -1;

                        AnaMenuyeDon();

                        break;
                }
            }
        }
    }
}
