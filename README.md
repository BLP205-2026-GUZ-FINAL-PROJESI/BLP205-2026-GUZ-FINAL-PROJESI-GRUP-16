# BLP 205 -- Modül 2: Yığın (Stack) ve Kuyruk (Queue)

## 1. Projenin amacı

Bu klasör, BLP 205 Veri Yapıları final projesinin 2. modülü için hazırlanmış bağımsız C++11 konsol uygulamasıdır. Ödünç kitap bekleyen öğrencilerin sırası bağlı liste tabanlı kuyrukta tutulur. Kuyruk üzerinde yapılan işlemlerin açıklamaları bağlı liste tabanlı yığında saklanır.

> Bu klasör yalnızca Modül 2'nin bağımsız test sürümüdür. Grup projesinin nihai sürümünde dört modülün ortak ana menü altında birleştirilmesi gerekir.

## 2. PDF yönergesindeki Modül 2 gereksinimleri

PDF yönergesine göre:
- Stack, bağlı liste tabanlı olmalıdır.
- İşlem açıklamaları `Push` ile eklenmeli, `Pop` ile çıkarılmalı, `Peek/Top` ile en üst kayıt gösterilmeli ve yığın listelenmelidir.
- Queue, ödünç kitap bekleyen öğrenci kayıtlarını tutmalıdır.
- Her öğrenci kaydında öğrenci numarası, ad-soyad ve talep edilen kitap bilgisi bulunmalıdır.
- `Enqueue` sona eklemeli, `Dequeue` ilk öğrenciyi hizmete alıp çıkarmalı, listeleme FIFO sırasını göstermelidir.
- Dinamik düğümler uygun zamanda `delete` ile serbest bırakılmalıdır.
- C++ kod tanımlayıcıları, yorumlar ve konsol mesajları Türkçe karakter içermemelidir. Bu nedenle kaynak kod ve konsol çıktıları ASCII karakterlerle yazılmıştır.

## 3. Kullanılan veri yapıları

### 3.1. Kuyruk (Queue -- FIFO)

`StudentQueue` sınıfı tek yönlü bağlı liste kullanır. `frontNode` kuyruğun başını, `rearNode` kuyruğun sonunu gösterir.

- `enqueue`: Öğrenciyi kuyruğun sonuna ekler.
- `dequeue`: İlk öğrenciyi kuyruktan çıkarır ve hizmete alır.
- `display`: Bekleyen öğrencileri ilk girenden son girene doğru listeler.
- `addFront`: Undo sırasında daha önce hizmet almış öğrenciyi kuyruğun başına geri koyar.
- `removeRear`: Undo sırasında en son eklenen öğrenciyi kuyruk sonundan kaldırır.
- `clear`: Kuyruk düğümlerini bellekten temizler.

### 3.2. Yığın (Stack -- LIFO)

`ActionStack` sınıfı işlem kayıtlarını tek yönlü bağlı listede tutar.

- `push`: Yeni işlem kaydını yığının en üstüne ekler.
- `pop`: En üstteki işlem kaydını çıkarır.
- `peek`: En üstteki işlem kaydını çıkarmadan gösterir.
- `display`: İşlem kayıtlarını en yeniden en eskiye doğru listeler.
- `clear`: Yığın düğümlerini bellekten temizler.

Undo işlemi, son işlem kaydını yığının tepesinden okur. Son işlem `ENQUEUE` ise son eklenen öğrenciyi kuyruk sonundan kaldırır. Son işlem `DEQUEUE` ise hizmet alan öğrenciyi kuyruğun başına geri ekler.

## 4. Dosya yapısı

| Dosya | Açıklama |
|---|---|
| `main.cpp` | Modül 2'yi bağımsız çalıştıran giriş noktası |
| `Models.h` | `Student`, `Action` ve `ActionType` tanımları |
| `Queue.h` | Bağlı liste tabanlı öğrenci kuyruğu |
| `Stack.h` | Bağlı liste tabanlı işlem yığını |
| `Modul2.h` | `runModul2()` fonksiyon bildirimi |
| `Modul2.cpp` | Modül menüsü, kullanıcı girdileri ve işlem akışı |
| `GOREV_DAGILIMI.md` | Modül sorumlusu ve katkı bilgileri |
| `TEST_SENARYOLARI.md` | Test adımları ve sonuçların durumu |
| `build.bat` | Windows için derleme ve çalıştırma yardımcısı |

## 5. Derleme ve çalıştırma (Windows 10)

Ön koşul: MSYS2 UCRT64 GCC/G++ ve Visual Studio Code kurulu olmalıdır.

### Önemli klasör önerisi

Projeyi OneDrive altındaki veya Türkçe karakter içeren bir klasör yerine şu konuma çıkarın:

```text
C:\BARAN_CEVIZ_MODUL2
```

VS Code'da `File > Open Folder` ile bu klasörü açın. Terminali açıp aşağıdaki komutu çalıştırın:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp Modul2.cpp -o modul2.exe
```

Derleme hatasız biterse çalıştırın:

```powershell
.\modul2.exe
```

Alternatif olarak Windows Dosya Gezgini'nden `build.bat` dosyasına çift tıklayabilirsiniz. Bu dosya derler, başarılı olursa programı başlatır ve pencerenin kapanmasını önlemek için bekler.

## 6. Menü özeti

| Seçenek | İşlev |
|---:|---|
| 1 | Öğrenci ekleme (Enqueue) |
| 2 | Sıradaki öğrenciye hizmet verme (Dequeue) |
| 3 | Bekleme kuyruğunu FIFO sırasıyla listeleme |
| 4 | İşlem geçmişini LIFO sırasıyla listeleme |
| 5 | Son işlemi geri alma (Undo / Stack Pop) |
| 6 | Son işlemi görüntüleme (Peek / Top) |
| 0 | Modül menüsünden çıkma |

## 7. Örnek kullanım

Üç öğrenci sırayla eklendiğinde FIFO listesi ekleme sırasını korur. `Dequeue` seçildiğinde ilk öğrenci hizmet alır ve kuyruktan çıkar. İşlem geçmişi LIFO mantığıyla en yeni kaydı ilk gösterir. `Peek` en üst kaydı silmeden gösterir. `Undo`, son `Enqueue` veya `Dequeue` işlemini tersine çevirir.

## 8. Bellek yönetimi

Stack ve Queue düğümleri `new` ile oluşturulur. `pop`, `dequeue`, `removeRear` ve `clear` işlemlerinde kaldırılan düğümler `delete` ile serbest bırakılır. `ActionStack` ve `StudentQueue` yıkıcıları (`destructor`) `clear()` çağırarak kalan düğümleri temizler. Kopyalama işlemleri, ham işaretçi sahipliğinin yanlışlıkla kopyalanmasını önlemek için devre dışı bırakılmıştır.

## 9. Test durumu ve bilinen sınırlılıklar

Testlerin hangi sürümde ve hangi ortamda yapıldığı `TEST_SENARYOLARI.md` dosyasında ayrılmıştır. Bu paket GCC ile temiz derlenmiş ve otomatik girdi kontrollerinden geçirilmiştir. Bu paket GCC ile C++11 standardında başarıyla derlenmiş ve Windows ortamında etkileşimli testlerden geçirilmiştir. Enqueue, Dequeue, FIFO listeleme, Stack LIFO listeleme, Peek, Undo ve boş Stack/Queue senaryoları başarıyla kontrol edilmiştir. 

Bu klasör bağımsız Modül 2 uygulamasıdır; Modül 1, 3 ve 4'ü veya grubun ortak ana menüsünü içermez.

## 10. Grup projesine entegrasyon

Bu bağımsız test sürümündeki `main.cpp`, yalnızca Modül 2'yi başlatır. Grup projesinde zaten bir `main()` fonksiyonu bulunacağından bu dosya ikinci kez eklenmemelidir. Grup ana menüsünden `Modul2.h` içindeki `runModul2()` fonksiyonu çağrılabilir.

Entegrasyon öncesinde grup üyeleri ortak dosya adlarını, fonksiyon imzalarını ve ana menü akışını birlikte kontrol etmelidir.


## Konsol dili

Programin menu, istem ve bilgilendirme mesajlari Turkcedir. PDF yonergesine uygun olarak C++ kod tanimlayicilari, yorumlar ve konsol mesajlarinda Turkce karakter yerine ASCII karakterler kullanilmistir. Ornek: `Ogrenci numarasi`, `Gecersiz secim`, `Islem gecmisi`.
