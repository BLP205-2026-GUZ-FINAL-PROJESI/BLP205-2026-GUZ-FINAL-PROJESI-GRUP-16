# TEST_SENARYOLARI -- BLP 205 Modül 2

Bu belge, Modül 2 kapsamında gerçekleştirilen otomatik ve etkileşimli testleri, beklenen sonuçları ve test durumlarını içerir.

## 1. Temel işlev testleri

| No | Test | Girdi / işlem | Gözlenen sonuç | Durum |
|---:|---|---|---|---|
| 1 | Öğrenci ekleme (Enqueue) | Bekleme kuyruğuna beş öğrenci ekleme | Öğrenciler başarıyla eklendi | Başarılı |
| 2 | FIFO listeleme | Menü seçeneği 3 | Öğrenciler eklenme sırasıyla listelendi | Başarılı |
| 3 | Dequeue | Menü seçeneği 2 | İlk sıradaki Buse Ceviz hizmet aldı ve kuyruktan çıkarıldı | Başarılı |
| 4 | İşlem geçmişi (LIFO) | Menü seçeneği 4 | En son işlem ilk sırada görüntülendi | Başarılı |
| 5 | Peek / Top | Menü seçeneği 6 | Yığının en üstündeki işlem gösterildi | Başarılı |
| 6 | Undo - Dequeue | Menü seçeneği 5 | Hizmet alan Buse Ceviz kuyruğun başına geri eklendi | Başarılı |
| 7 | Undo sonrası FIFO kontrolü | Menü seçeneği 3 | Buse Ceviz tekrar kuyruğun ilk sırasında görüntülendi | Başarılı |

## 2. Boş veri testleri

| No | Test | Girdi / işlem | Gözlenen sonuç | Durum |
|---:|---|---|---|---|
| 8 | Boş Queue listeleme | Menü seçeneği 3 | Kuyruğun boş olduğu mesajı gösterildi | Başarılı |
| 9 | Boş Stack listeleme | Program yeniden başlatıldıktan sonra menü seçeneği 4 | İşlem geçmişinin boş olduğu mesajı gösterildi | Başarılı |
| 10 | Boş Queue Dequeue | Menü seçeneği 2 | Hizmet verilecek öğrenci olmadığı mesajı gösterildi | Başarılı |

## 3. Otomatik test kontrolleri

Önceki geliştirme ve doğrulama aşamasında aşağıdaki kontroller otomatik girdi testleriyle gerçekleştirilmiştir.

| No | Kontrol | Beklenen sonuç | Sonuç |
|---:|---|---|---|
| 11 | C++11 derlemesi | Derleyici hatasız tamamlanır | Başarılı |
| 12 | FIFO ve Dequeue akışı | İlk eklenen öğrenci ilk hizmet alır | Başarılı |
| 13 | LIFO geçmişi ve Peek | Son işlem en üstte görünür; Peek kaydı silmez | Başarılı |
| 14 | Undo-Dequeue | Hizmet alan öğrenci kuyruğun başına döner | Başarılı |
| 15 | Boş Queue / boş Stack | Uygun bilgilendirme mesajı verilir | Başarılı |
| 16 | Undo-Enqueue | Son eklenen öğrenci kuyruk sonundan kaldırılır | Başarılı |

## 4. Henüz ayrıca doğrulanması gereken testler

Aşağıdaki senaryolar bu test oturumunda ayrıca uygulanmamıştır. Nihai grup projesine entegrasyon ve son kontrol sırasında denenmelidir.

| No | Test | Uygulama | Beklenen sonuç |
|---:|---|---|---|
| 17 | Boş Stack Peek | İşlem yapılmadan 6 seçilir | İşlem geçmişinin boş olduğu belirtilir |
| 18 | Boş Stack Undo | İşlem yapılmadan 5 seçilir | Geri alınacak işlem olmadığı belirtilir |
| 19 | Geçersiz seçim | Harf, 7 veya -1 girilir | Hata mesajı gösterilir ve yeniden seçim istenir |
| 20 | Boş metin | Öğrenci alanlarından birine boş giriş yapılır | Boş giriş kabul edilmez |
| 21 | Tek öğrenciyi Dequeue etme | Bir öğrenci eklenir, 2 ve ardından 3 seçilir | Öğrenci çıkarılır ve kuyruk boş görünür |

## 5. Test ortamı ve derleme

- İşletim sistemi: Windows
- IDE: Visual Studio Code
- Derleyici: GCC / G++ (MSYS2 UCRT64)
- Dil standardı: C++11

Derleme komutu:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp Modul2.cpp -o modul2.exe
```

PowerShell çalıştırma komutu:

```powershell
.\modul2.exe
```

Modül 2 paketi Windows ortamında başarıyla derlenmiş ve temel işlevleri etkileşimli olarak test edilmiştir.

## 6. Test kanıtları

Modül 2'nin çalışmasını gösteren ekran görüntüleri `screenshots/` klasöründe saklanmaktadır.

Alınan ekran görüntüleri:

1. Ana menü.
2. FIFO kuyruk listesi.
3. Dequeue işlemi.
4. Stack işlem geçmişi.
5. Peek işlemi.
6. Undo işlemi.
7. Undo sonrasında kuyruğun kontrolü.
8. Boş kuyruk testi.
9. Boş Stack testi.
10. Boş kuyrukta Dequeue testi.

Bu ekran görüntüleri gerçekleştirilen testlerin görsel kanıtlarıdır.

## 7. Entegrasyon sonrası kontrol

Bu paket Modül 2'nin bağımsız test sürümüdür. Grup projesinin ortak ana menüsüne entegrasyon sonrasında Modül 2 fonksiyonları yeniden test edilmelidir.

Diğer modüllerle birlikte çalışması, ortak menü akışı ve grup projesinin bütünleşik testleri ayrıca doğrulanmalıdır.