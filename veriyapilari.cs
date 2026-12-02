using System;
using System.Collections.Generic;
namespace KampusRotaSistemi
{
class Kitap
    {
        public int ID;
        public string Ad;
        public int Sayfa;

        public Kitap(int id, string ad, int sayfa)
        {
            ID = id;
            Ad = ad;
            Sayfa = sayfa;
        }
    }
    class Program
    {
        static List<Kitap> kitaplar = new List<Kitap>()
        {
              new Kitap(1, "Kürk mantolu madonna", 160),
               new Kitap(2, "Küçük prens", 112),
               new Kitap(3, "Şeker portakalı", 200),
              new Kitap(4, "don kişot", 400),
            new Kitap(5, "1984", 352),
            new Kitap(6, "Suç ve ceza", 687),
                new Kitap(7, "Simyacı",  184),
                    new Kitap(8, "Hayvan çiftliği",  152),
                new Kitap(9, "Beyaz diş",  256),
                new Kitap(10, "Satranç",  88),
                new Kitap(11, "Dönüşüm",  104),
                new Kitap(12, "Sefiller",  1728),
                    new Kitap(13, "Fareler ve insanlar",  128),
                        new Kitap(14, "Martin eden",  520),
                new Kitap(15, "Şibumi",  480),
                    new Kitap(16, "Olasılıksız",  696),
                new Kitap(17, "Tutunamayanlar",  724),
                new Kitap(18, "İnce memed",  436),
                new Kitap(19, "Kuyucaklı yusuf", 222)
        };
        static void KitaplariGoster()
        {
              Console.WriteLine("\nID\t kitap adı\t\t sayfa");
            foreach (Kitap kitap in kitaplar)
            {
                     Console.WriteLine(kitap.ID + "\t" + kitap.Ad + "\t" + kitap.Sayfa);
            }
        }
        static void BubbleSort()
        {
               for (int i = 0; i < kitaplar.Count - 1; i++)
            {
                    for (int j = 0; j < kitaplar.Count - i - 1; j++)
                {
                       if (kitaplar[j].Sayfa > kitaplar[j + 1].Sayfa)
                    {
                         Kitap gecici = kitaplar[j];
                          kitaplar[j] = kitaplar[j + 1];
                          kitaplar[j + 1] = gecici;
                    }
                }
            }
              Console.WriteLine("\n Bubble sort ile sıralandı");
            KitaplariGoster();
          }
        static void InsertionSort()
         {
              for (int i = 1; i < kitaplar.Count; i++)
            {
                Kitap secilen = kitaplar[i];
                int j = i - 1;

                 while (j >= 0 && kitaplar[j].Sayfa > secilen.Sayfa)
                 {
                    kitaplar[j + 1] = kitaplar[j];
                    j--;
                }
                   kitaplar[j + 1] = secilen;
             }
            Console.WriteLine("\n İnsertion sort ile sıralandı");
            KitaplariGoster();
        }
          static void QuickSort(int baslangic, int bitis)
        {
             if (baslangic < bitis)
            {
                   int pivot = kitaplar[bitis].ID;
                int i = baslangic - 1;
                for (int j = baslangic; j < bitis; j++)
                {
                       if (kitaplar[j].ID < pivot)
                    {
                        i++;
                           Kitap gecici = kitaplar[i];
                          kitaplar[i] = kitaplar[j];
                        kitaplar[j] = gecici;
                    }
                  }
                Kitap temp = kitaplar[i + 1];
                  kitaplar[i + 1] = kitaplar[bitis];
                 kitaplar[bitis] = temp;
                 int orta = i + 1;
                  QuickSort(baslangic, orta - 1);
                QuickSort(orta + 1, bitis);
            }
         }
        static void BinarySearch()
         {
            QuickSort(0, kitaplar.Count - 1);
            Console.Write("\n arancak kitap id: ");
            int aranan = Convert.ToInt32(Console.ReadLine());
              int sol = 0;
              int sag = kitaplar.Count - 1;
                 while (sol <= sag)
            {
                int orta = (sol + sag) / 2;
                if (kitaplar[orta].ID == aranan)
                {
                    Console.WriteLine("kitap bulundu: " + kitaplar[orta].Ad);
                    Console.WriteLine(": " + kitaplar[orta].Sayfa);
                    return;
                }
                else if (kitaplar[orta].ID < aranan)
                {
                    sol = orta + 1;
                }
                else
                {
                    sag = orta - 1;
                }
            }
            Console.WriteLine("kitap bulunamadı");
        }
        static void Main(string[] args)
        {
            Console.Clear();
            Console.WriteLine("     KÜTÜPHANE OTOMASYONUNA HOŞGELDİNİZ");
            Console.WriteLine("Doğuş Üniversitesi Bilgisayar Programcılığı Öğrencileri");
            int secim = -1;
            Console.WriteLine();
            while (secim != 0)
            {
                Console.WriteLine("İstediğiniz işlemin numarasını yazarak gerçekleştirebilirsiniz");
                  Console.WriteLine("                     1 - Bubble sort");
                 Console.WriteLine("                     2 - Insertion sort");
                  Console.WriteLine("                     3 - Quick sort");
                  Console.WriteLine("                     4 - Binary search");
                  Console.WriteLine("                     5 - Kitaplari sistele");
                Console.WriteLine("                     0 - Çıkış");
                Console.WriteLine();
                Console.Write("Seçiminiz: ");
                if (!int.TryParse(Console.ReadLine(), out secim))
                {
                    Console.WriteLine("hatalı giris");
                    secim = -1;
                    continue;
                }
                switch (secim)
                {
                    case 1:
                        BubbleSort();
                        break;
                    case 2:
                        InsertionSort();
                        break;
                    case 3:
                     QuickSort(0, kitaplar.Count - 1);
                       Console.WriteLine("Kitaplar id ye göre sıralandı");
                         KitaplariGoster();
                        break;
                    case 4:
                         BinarySearch();
                        break;
                    case 5:
                        KitaplariGoster();
                        break;
                    case 0:
                        Console.WriteLine("Program kapatıldı");
                        break;
                    default:
                        Console.WriteLine("Hatalı seçim");
                        break;
                }
            }
        }
    }
}